// RESONIK R3: CW decoder from the speaker line.
//
// The V4B board wires the speaker output to GPIO11, ADC2 channel 0. A task on
// core 0 samples it at 4 kHz and feeds CwDecoder.h; the main loop only draws.
// ADC2 is shared with the Wi-Fi radio, so the decoder needs Wi-Fi off: the
// full-screen page pauses Wi-Fi while it is open, the strip on the normal
// screen simply waits until Wi-Fi is off (for instance after the time sync).

#include "Common.h"
#include "Patches.h"
#include "Diag.h"
#include "TcpMode.h"
#include "Themes.h"
#include "Utils.h"
#include "Menu.h"
#include "Draw.h"
#include "CwAudio.h"
#include "PskReporter.h"
#include <esp_heap_caps.h>
#include "CwDecoder.h"
#include "Ft8.h"
#include "Resonik.h"

#include <WiFi.h>
#include <esp_adc/adc_oneshot.h>
#include <esp_timer.h>
#include <driver/gpio.h>
#include <driver/gptimer.h>
#include <freertos/semphr.h>

#define CW_FS         4000      // Sample rate, Hz
#define CW_BLOCK      24        // Samples handed to the decoder at a time
#define CW_ADC_UNIT   ADC_UNIT_2
#define CW_ADC_CH     ADC_CHANNEL_0   // GPIO11

uint8_t cwStripIdx = 0;   // Off by default: sampling GPIO11 can be heard faintly on the speaker
const char *const cwStripDesc[2] = { "Off", "On" };

static CwDecoder decoder;
static SemaphoreHandle_t lock = nullptr;
static adc_oneshot_unit_handle_t adc = nullptr;
static volatile bool want = false;        // The main loop wants samples
static bool padDetachPending = false;
static volatile bool sampling = false;    // The task is sampling
static volatile uint16_t audioLevel = 0;  // Mean deviation of the raw samples, ADC counts
static volatile uint32_t adcErrors = 0;
static volatile uint32_t timingRestarts = 0;  // Sampler fell behind and lost samples

static bool wifiPaused = false;           // The page switched Wi-Fi off and owes it back
static uint32_t lastPoll = 0;
static char shownText[CwDecoder::TEXT_MAX + 1];
static bool shownKey = false;
static int shownWpm = 0;

// FT8 (Ft8.cpp) borrows the sampler: at 6 kHz (R5) the samples go into its ring
static volatile int ft8Fs = 6000;          // R5: 6000 or 12000, from the Decoder Audio setting

// RESONIK R5: Decoder Audio (Menu -> Ham & SWL): how much of the radio's
// sound the FT8/FT4 and Digital pages take in. 3 kHz (sampled at 6 kHz) holds
// everything these modes use and is half the work, so the radio and Web
// Control stay quick; 6 kHz (sampled at 12 kHz, as R3 and R4) is the fuller
// input, at twice the work.
uint8_t decAudioIdx = 0;
const char *const decAudioDesc[2] = { "3 kHz fast", "6 kHz full" };
int decoderSampleRate() { return(decAudioIdx ? 12000 : 6000); }
static int16_t *volatile ft8Ring = nullptr;
static uint32_t ft8RingSize = 0;
static volatile uint32_t ft8Written = 0;   // Samples written since the start

// RESONIK R4 (test): audio for the Web Control page, 8 kHz, with Wi-Fi on.
// GPIO11 is on ADC2, which Wi-Fi shares, so reads can fail; they are counted.
#define WEB_FS        8000
#define WEB_RING      16384                  // About 2 s
static volatile bool webAudio = false;
static int16_t *webRing = nullptr;
static volatile uint32_t webWritten = 0;

// With Wi-Fi on, the sampler must not busy-wait: core 0 also runs Wi-Fi, and
// its idle task starved until the task watchdog restarted the radio (R4
// test 1). Then a hardware timer wakes the sampler for each sample instead.
static TaskHandle_t samplerTask = nullptr;
static gptimer_handle_t webTimer = nullptr;
static bool webTimerOn = false;
static int webTimerFs = 0;
static volatile bool timedSampling = false;  // Wi-Fi is on: use the timer
// Timed sampling statistics for the Web Control page (R4 test)
static volatile uint32_t readUsMax = 0, readUsAvg = 0, samplesLate = 0;
static volatile uint32_t samplesCaughtUp = 0;   // Missed ticks: filled in (web) or taken late (decoders)
static volatile uint32_t webOverrun = 0;        // Lost because the ring was not read in time

static bool IRAM_ATTR webTimerAlarm(gptimer_handle_t, const gptimer_alarm_event_data_t *, void *)
{
  BaseType_t woken = pdFALSE;
  if(samplerTask) vTaskNotifyGiveFromISR(samplerTask, &woken);
  return(woken == pdTRUE);
}

static void webTimerRun(bool on, int fs)
{
  if(on == webTimerOn && (!on || fs == webTimerFs)) return;
  if(!webTimer)
  {
    gptimer_config_t cfg = {};
    cfg.clk_src = GPTIMER_CLK_SRC_DEFAULT;
    cfg.direction = GPTIMER_COUNT_UP;
    cfg.resolution_hz = 1000000;
    if(gptimer_new_timer(&cfg, &webTimer) != ESP_OK) { webTimer = nullptr; return; }
    gptimer_event_callbacks_t cbs = {};
    cbs.on_alarm = webTimerAlarm;
    gptimer_register_event_callbacks(webTimer, &cbs, nullptr);
    gptimer_enable(webTimer);
  }
  if(webTimerOn) gptimer_stop(webTimer);
  webTimerOn = false;
  if(!on) return;
  // Whole microseconds: 125 us for 8 kHz, 250 for 4 kHz, 83 for 12 kHz
  // (slightly fast; the sampler skips a tick now and then to stay exact)
  gptimer_alarm_config_t alarm = {};
  alarm.alarm_count = 1000000 / fs;
  alarm.reload_count = 0;
  alarm.flags.auto_reload_on_alarm = true;
  gptimer_set_alarm_action(webTimer, &alarm);
  gptimer_start(webTimer);
  webTimerOn = true;
  webTimerFs = fs;
}

//
// R6: the CW decoder finds the note by itself. Every half second the last
// 128 ms of sound is measured at 20 Hz steps across the filter's passband;
// a tone that stands well above the rest, at the same place twice in a row,
// becomes the decoder's pitch. Without one the pitch stays where it was.
//
#define TONE_N 512
static int16_t toneHist[TONE_N];
static int toneHistPos = 0, toneSince = 0;
static float tonePow[64];
static int toneCand = 0;
static volatile int toneLo = 300, toneHi = 1200;   // Search range, Hz (set from the filter)
static volatile int toneFound = 0;                 // Last pitch found, 0 none yet
static volatile bool toneAuto = true;
static volatile uint32_t toneManualUntil = 0;    // R6: placed by hand in the browser

static int toneSearch()
{
  int lo = toneLo, hi = toneHi;
  int nb = (hi - lo) / 20 + 1;
  if(nb > 64) nb = 64;
  for(int b = 0 ; b < nb ; b++)
  {
    float f = lo + b * 20, c = 2.0f * cosf(2.0f * (float)M_PI * f / CW_FS), q1 = 0, q2 = 0;
    for(int i = 0 ; i < TONE_N ; i++)
    {
      float q0 = c * q1 - q2 + toneHist[(toneHistPos + i) % TONE_N];
      q2 = q1; q1 = q0;
    }
    float p = q1 * q1 + q2 * q2 - c * q1 * q2;
    tonePow[b] = tonePow[b] * 0.6f + p * 0.4f;
  }
  // Peak against the median of the band
  float sorted[64];
  memcpy(sorted, tonePow, nb * sizeof(float));
  for(int i = 1 ; i < nb ; i++) for(int j = i ; j > 0 && sorted[j] < sorted[j - 1] ; j--) { float t = sorted[j]; sorted[j] = sorted[j - 1]; sorted[j - 1] = t; }
  float med = sorted[nb / 2];
  int best = 0;
  for(int b = 1 ; b < nb ; b++) if(tonePow[b] > tonePow[best]) best = b;
  if(tonePow[best] < med * 8.0f) { toneCand = 0; return(0); }
  // Between bins: the stronger neighbour pulls the estimate
  float f = lo + best * 20;
  if(best > 0 && best < nb - 1)
  {
    float a = tonePow[best - 1], m = tonePow[best], b2 = tonePow[best + 1];
    float den = a - 2 * m + b2;
    if(den != 0) f += 10.0f * (a - b2) / den;
  }
  int fi = (int)(f + 0.5f);
  bool same = toneCand && abs(fi - toneCand) <= 30;
  toneCand = fi;
  return(same ? fi : 0);
}

static void sampler(void *)
{
  int16_t buf[CW_BLOCK];
  int n = 0;
  int64_t next = 0;
  // Sample times as base + k * 1e6 / fs, so 12 kHz is exact: whole
  // microsecond steps gave 83 us = 12048 Hz, 0.4 % fast (about 2 dB of FT8)
  int64_t base = 0;
  uint64_t k = 0;
  int lastFs = 0;
  uint32_t sinceYield = 0;
  uint32_t webInterp = 0;          // Web audio: missed ticks to fill in
  int webLast = 2048;
  float dc = 2048, dev = 0;
  uint32_t devCount = 0;

  for(;;)
  {
    // R5: not while a web request (time, propagation, new version) is being
    // made. Both run on this core and neither lets go of it: with Wi-Fi on,
    // this task gives the others one tick in every 100 ms, and a TLS
    // handshake wants the processor for seconds. Together the idle task did
    // not run for 5 s and the task watchdog restarted the radio: three
    // minutes after joining Wi-Fi, when the new version check came, with a
    // decoder page open (Mohammad, 21 Nov, Digital page at 6 kHz audio).
    if(!want || !adc || netJobsBusy())
    {
      if(sampling) diagStep(31);
      sampling = false;
      webTimerRun(false, 0);
      vTaskDelay(pdMS_TO_TICKS(50));
      continue;
    }
    int16_t *ring = ft8Ring;
    bool web = !ring && webAudio && webRing;
    bool timed = timedSampling;
    int fs = ring ? (int)ft8Fs : web ? WEB_FS : CW_FS;
    if(!sampling || fs != lastFs)
    {
      diagStep(30);
      sampling = true;
      n = 0;
      lastFs = fs;
      base = next = esp_timer_get_time();
      k = 0;
    }
    webTimerRun(timed, fs);

    // Web audio: sleep until the timer says so. Decoders (Wi-Fi off): busy-wait
    // to the next sample time, steady timing matters more than the idle core
    if(timed)
    {
      // Timer ticks not yet sampled; a few behind are caught up, more are dropped
      static uint32_t backlog = 0;
      if(!backlog)
      {
        uint32_t c = ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(5));
        if(!c) continue;
        if(c > 32) { samplesLate += c - 32; c = 32; }
        if(c > 1) samplesCaughtUp += c - 1;
        // Web audio: one fresh reading, the missed ones filled in between
        // (a burst of late readings sounds like a buzz). Decoders: catch up.
        if(web && c > 1) { webInterp = c - 1; c = 1; }
        backlog = c;
      }
      backlog--;
      // Ahead of the exact rate (12 kHz on an 83 us timer): skip this tick
      if((int64_t)((k + 1) * 1000000ULL / (uint64_t)fs) > esp_timer_get_time() - base + 40) continue;
    }
    else while(esp_timer_get_time() < next);
    k++;
    next = base + (int64_t)(k * 1000000ULL / (uint64_t)fs);

    int v = 0;
    int64_t t0 = timed ? esp_timer_get_time() : 0;
    if(adc_oneshot_read(adc, CW_ADC_CH, &v) != ESP_OK)
    {
      adcErrors++;
      v = (int)dc;
    }
    if(timed)
    {
      uint32_t us = (uint32_t)(esp_timer_get_time() - t0);
      if(us > readUsMax) readUsMax = us;
      readUsAvg = (readUsAvg * 255 + us * 16) / 256;      // x16, smoothed
      // Always leave the idle task a moment, even when behind: without it the
      // task watchdog restarted the radio (R4 tests 1 and 2)
      // Every 100 ms: enough for the watchdog. Every 10 ms (test 3 to 6)
      // left a 1 ms hole each time, 10 % of the sound filled in.
      if(++sinceYield >= (uint32_t)fs / 10)
      {
        sinceYield = 0;
        vTaskDelay(1);
      }
    }

    // Audio level for the input check on the page
    dc += (v - dc) * 0.001f;
    dev += fabsf(v - dc);
    if(++devCount >= (uint32_t)fs / 2)
    {
      audioLevel = (uint16_t)(dev / devCount);
      dev = 0;
      devCount = 0;
    }

    if(ring)
    {
      ring[ft8Written % ft8RingSize] = (int16_t)v;
      ft8Written = ft8Written + 1;
    }
    else if(web)
    {
      for(uint32_t i = 1; i <= webInterp; i++)
      {
        webRing[webWritten % WEB_RING] = (int16_t)(webLast + (v - webLast) * (int)i / (int)(webInterp + 1));
        webWritten = webWritten + 1;
      }
      webInterp = 0;
      webLast = v;
      webRing[webWritten % WEB_RING] = (int16_t)v;
      webWritten = webWritten + 1;
    }
    else buf[n++] = (int16_t)v;

    if(n == CW_BLOCK)
    {
      // R6: after a retune (settled for two seconds), a frequency marker in
      // the text, so what follows can be told from what came before
      static uint32_t markFreq = 0, seenFreq = 0, seenAt = 0;
      uint32_t f = currentFrequency;
      if(f != seenFreq) { seenFreq = f; seenAt = millis(); }
      char mark[16] = "";
      if(!markFreq) markFreq = f;
      else if(f != markFreq && millis() - seenAt > 2000)
      {
        markFreq = f;
        snprintf(mark, sizeof(mark), "=%lu.%lu=", (unsigned long)(f / 1000), (unsigned long)(f % 1000 / 100));
      }
      // R6: the note finder (CW page only, at the CW rate)
      int newTone = 0;
      if(!toneAuto && (int32_t)(toneManualUntil - millis()) <= 0) toneAuto = true;
      // The search also makes the passband spectrum for the web waterfall, so
      // it runs with the tone placed by hand too; only its result waits
      // (Mohammad, 2 Dec: the waterfall stood still after a click)
      if(fs == CW_FS)
      {
        for(int i = 0 ; i < n ; i++) { toneHist[toneHistPos] = buf[i]; toneHistPos = (toneHistPos + 1) % TONE_N; }
        if((toneSince += n) >= CW_FS / 2) { toneSince = 0; newTone = toneSearch(); if(!toneAuto) newTone = 0; }
      }
      xSemaphoreTake(lock, portMAX_DELAY);
      if(newTone && abs(newTone - (int)decoder.getTone()) > 15) decoder.setTone(newTone);
      if(newTone) toneFound = newTone;
      if(mark[0]) decoder.putMarker(mark);
      decoder.push(buf, n);
      xSemaphoreGive(lock);
      n = 0;
    }

    // Let the idle task run now and then, or the watchdog bites
    if(!timed && ++sinceYield >= (uint32_t)fs / 2)
    {
      sinceYield = 0;
      vTaskDelay(1);
      // FT8 counts samples against the clock: catch up rather than skip
      if(!ring && !web) { base = next = esp_timer_get_time(); k = 0; }
    }
    // Fell far behind (interrupts): start the timing again
    if(!timed && esp_timer_get_time() - next > 10000) { base = next = esp_timer_get_time(); k = 0; timingRestarts++; }
  }
}

void cwAudioInit()
{
  lock = xSemaphoreCreateMutex();
  decoder.begin(CW_FS, cwPitch());
  xTaskCreatePinnedToCore(sampler, "cwaudio", 4096, nullptr, 2, &samplerTask, 0);
}

static bool adcOpen()
{
  if(adc) return(true);
  adc_oneshot_unit_init_cfg_t unit = {};
  unit.unit_id = CW_ADC_UNIT;
  if(adc_oneshot_new_unit(&unit, &adc) != ESP_OK) { adc = nullptr; return(false); }
  adc_oneshot_chan_cfg_t ch = {};
  ch.atten = ADC_ATTEN_DB_12;
  ch.bitwidth = ADC_BITWIDTH_DEFAULT;
  if(adc_oneshot_config_channel(adc, CW_ADC_CH, &ch) != ESP_OK)
  {
    adc_oneshot_del_unit(adc);
    adc = nullptr;
    return(false);
  }
  return(true);
}

static bool wifiOn() { return(WiFi.getMode() != WIFI_MODE_NULL); }

// The CW decoder page, or the FT8 page, which uses the same sampler
static bool pageOpen() { return(currentCmd == CMD_CWDEC || currentCmd == CMD_FT8 || currentCmd == CMD_DIGI); }

// Somebody is using the radio over Wi-Fi: a Web Control page in a browser, or
// a program on the TCP port (CAT TS-480 or the ad hoc remote). The pages then
// run with Wi-Fi on instead of switching it off for themselves.
static bool wifiInUse() { return(webControlActive() || tcpClientActive()); }

// FT8 page (Ft8.cpp): hand the sampler a ring, or nullptr to give it back
void audioFt8Ring(int16_t *ring, uint32_t size, int fs)
{
  if(ring) { ft8Fs = fs; ft8RingSize = size; ft8Written = 0; }
  ft8Ring = ring;
  // Let a sample in flight land before the caller frees the old ring
  if(!ring) { int64_t t = esp_timer_get_time(); while(esp_timer_get_time() - t < 300); }
}

uint32_t audioFt8Written() { return(ft8Written); }

void audioWebStream(bool on)
{
  if(on && !webRing)
    webRing = (int16_t *)heap_caps_malloc(WEB_RING * sizeof(int16_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  webAudio = on && webRing;
}

bool audioWebStreaming() { return(webAudio && sampling); }
bool audioSampling() { return(sampling); }   // R5: a decoder or Listen is reading the audio

// Copy the samples written since *pos (at most max); the oldest are skipped
// when the reader fell more than a ring behind
void audioTimedStats(uint32_t *avgUs, uint32_t *maxUs, uint32_t *late, uint32_t *caughtUp, uint32_t *overrun)
{
  *avgUs = readUsAvg / 16;
  *maxUs = readUsMax;
  *late = samplesLate;
  *caughtUp = samplesCaughtUp;
  *overrun = webOverrun;
  readUsMax = 0;
}

uint32_t audioWebBacklog(uint32_t pos) { return(webRing ? webWritten - pos : 0); }

uint32_t audioWebRead(int16_t *dst, uint32_t max, uint32_t *pos)
{
  if(!webRing) return(0);
  uint32_t w = webWritten;
  if(w - *pos > WEB_RING - 256) { webOverrun += (w - 2048) - *pos; *pos = w - 2048; }
  uint32_t n = 0;
  while(*pos != w && n < max) dst[n++] = webRing[(*pos)++ % WEB_RING];
  return(n);
}
uint16_t audioInputLevel() { return(audioLevel); }
uint32_t audioTimingRestarts() { return(timingRestarts); }
uint32_t audioAdcErrors() { return(adcErrors); }

// RESONIK R5: the decoded text and speed, for the browser
void cwWebText(char *buf, int size, int *wpm)
{
  if(!lock) { buf[0] = '\0'; *wpm = 0; return; }
  xSemaphoreTake(lock, portMAX_DELAY);
  strncpy(buf, decoder.getText(), size - 1);
  buf[size - 1] = '\0';
  *wpm = decoder.getWpm();
  xSemaphoreGive(lock);
}

bool cwStripShown()
{
  return(cwStripIdx && currentMode == CW && !sleepOn());
}

// R6: the CW page decodes where the radio is, but there is no Morse on FM or
// on an AM broadcast station (Mohammad, 2 Dec: opened from the browser on FM,
// it stayed on 93.4 MHz). There it goes to CW on the frequency it was last
// used on (at first 14.050 MHz, the 20 m CW segment) with the 0.5k filter,
// and leaving the page puts the radio back where it was.
static uint32_t cwPageFreq = 14050000;
static bool cwPageMoved = false;

static void cwPageToCw()
{
  tuneToFrequency(cwPageFreq, CW);
  setBandwidthHz(500);
}

void cwPageOpen()
{
  currentCmd = CMD_CWDEC;
  netQuickTimeCheck();   // R6: fresh time for the log
  if(currentMode == FM || currentMode == AM)
  {
    ft8SaveRadio();
    cwPageMoved = true;
    cwPageToCw();
    statusShow("CW decoder", "No Morse here: to CW");
  }
}

void cwPageClear()
{
  xSemaphoreTake(lock, portMAX_DELAY);
  decoder.clearText();
  xSemaphoreGive(lock);
}

bool cwAudioTick()
{
  bool page = pageOpen() && !sleepOn();

  // CW page: at least a steady receiver level for the decoder, whatever the
  // volume setting (the knob tunes on this page). The speaker stays on, so the
  // signal can still be heard; the user's volume comes back on leaving.
  // R5: the same level as the FT8 page (50, was 45), and never below the
  // user's own volume: a user report on R4 said the sound dropped sharply on
  // opening the page and nothing decoded, while FT8 at 50 worked.
  static bool cwLevel = false;
  bool cwPage = currentCmd == CMD_CWDEC;
  if(cwPage && !cwLevel) { rx.setVolume(volume > CW_PAGE_VOLUME ? volume : CW_PAGE_VOLUME); cwLevel = true; }
  else if(!cwPage && cwLevel)
  {
    rx.setVolume(volume);
    cwLevel = false;
    // R6: the CW frequency for the next time, and back to where the radio was
    // Only a CW frequency is kept (Mohammad, 2 Dec: 14.074 from FT8 came back)
    if(currentMode == CW && currentFrequency >= 1800000 && currentFrequency <= 30000000) cwPageFreq = currentFrequency;
    if(cwPageMoved) { cwPageMoved = false; ft8RestoreRadio(); }
  }
  // R6: FM chosen while the page is open (the VHF button in Web Control):
  // the page closes and the radio stays on FM
  if(cwPage && currentMode == FM)
  {
    currentCmd = CMD_NONE;
    if(cwPageMoved) { cwPageMoved = false; ft8RestoreRadioKeepHere(); }
    statusShow("CW decoder closed", "FM chosen");
  }

  // The page owns Wi-Fi while it is open and gives it back afterwards
  // (not while a web request runs: Wi-Fi off under it crashes the radio)
  // Not while Web Control is open: then the page runs with Wi-Fi on, so it
  // can be watched and used from the browser (R4 test). R5: nor while a
  // program is on the TCP port
  // R10: PSK Reporter "Live": the FT8 page pauses decoding and asks for
  // Wi-Fi for as long as a send takes, then it goes off again below
  bool pskBreak = page && pskBreakActive();
  static bool pskBreakInit = false;
  if(pskBreak)
  {
    if(wifiPaused) { wifiPaused = false; netInit(wifiModeIdx); pskBreakInit = true; }
    else if(!wifiOn() && !pskBreakInit) { netInit(wifiModeIdx); pskBreakInit = true; }
  }
  else pskBreakInit = false;

  if(page && !pskBreak && wifiOn() && !wifiPaused && !netJobsBusy() && !wifiInUse())
  {
    netStop();
    wifiPaused = true;
  }
  else if(!page && wifiPaused)
  {
    wifiPaused = false;
    netInit(wifiModeIdx);
  }

  // R7: the decoders run on the Default DSP patch (an uploaded one such as
  // V2 comes back when they close)
  patchesDecoderDefault(page || cwStripShown());

  timedSampling = wifiOn();
  bool need = (page && (!wifiOn() || wifiInUse())) || (cwStripShown() && !wifiOn()) || (webAudio && !page);
  if(need && !want)
  {
    // Connect the pad to the ADC again (it is detached while idle)
    if(adcOpen())
    {
      adc_oneshot_chan_cfg_t ch = {};
      ch.atten = ADC_ATTEN_DB_12;
      ch.bitwidth = ADC_BITWIDTH_DEFAULT;
      adc_oneshot_config_channel(adc, CW_ADC_CH, &ch);
      want = true;
    }
  }
  else if(!need && want)
  {
    want = false;
    padDetachPending = true;
  }
  // Once the task has stopped, detach the pad: an ADC left on GPIO11 couples
  // a faint buzz into the speaker line (found by the epiHATR FT8 fork)
  if(padDetachPending && !sampling)
  {
    padDetachPending = false;
    gpio_reset_pin((gpio_num_t)11);
    pinMode(11, INPUT);
  }

  // Follow the CW pitch of the current filter. R6: when the filter changes the
  // pitch starts at its centre and the note finder searches its passband
  static int lastPitch = 0;
  if(want && cwPitch() != lastPitch)
  {
    lastPitch = cwPitch();
    int half = lastPitch <= 500 ? 250 : lastPitch <= 700 ? 450 : 500;
    toneLo = lastPitch - half < 250 ? 250 : lastPitch - half;
    toneHi = lastPitch + half > 1500 ? 1500 : lastPitch + half;
    toneFound = 0;
    xSemaphoreTake(lock, portMAX_DELAY);
    decoder.setTone(lastPitch);
    xSemaphoreGive(lock);
  }

  // Redraw when the text, the key or the speed changed (polled at 10 Hz)
  if(!sampling || millis() - lastPoll < 100) return(false);
  lastPoll = millis();
  xSemaphoreTake(lock, portMAX_DELAY);
  bool changed = strcmp(shownText, decoder.getText()) || shownKey != decoder.isKeyDown() || shownWpm != decoder.getWpm();
  strcpy(shownText, decoder.getText());
  shownKey = decoder.isKeyDown();
  shownWpm = decoder.getWpm();
  xSemaphoreGive(lock);
  return(changed || page);
}

//
// Drawing
//

#define CW_RGB(c)  ((uint16_t)((((c) >> 8) & 0xF800) | (((c) >> 5) & 0x07E0) | (((c) >> 3) & 0x001F)))
#define CW_NAVY    CW_RGB(0x073A4B)
#define CW_DEEP    CW_RGB(0x041F29)
#define CW_TRACK   CW_RGB(0x0E4A5E)
#define CW_GREEN   CW_RGB(0x06D7A0)
#define CW_BLUE    CW_RGB(0x108AB1)
#define CW_YELLOW  CW_RGB(0xFFD167)
#define CW_MUTED   CW_RGB(0x8FB3C0)
#define CW_TEXT    CW_RGB(0xC7DCE3)

static void levelBar(int x, int y, int w, int h)
{
  uint8_t lvl;
  bool key;
  xSemaphoreTake(lock, portMAX_DELAY);
  lvl = decoder.getLevel();
  key = decoder.isKeyDown();
  xSemaphoreGive(lock);

  spr.fillRoundRect(x, y, w, h, h / 2, CW_TRACK);
  int f = w * lvl / 100;
  if(sampling && f > h) spr.fillRoundRect(x, y, f, h, h / 2, key ? CW_GREEN : CW_BLUE);
  spr.drawFastVLine(x + w * 55 / 100, y - 2, h + 4, CW_YELLOW);
}

// The last lines of text that fit the width, newest at the bottom
static int wrapLines(const char *text, const lgfx::IFont *font, int width, const char *lines[], int len[], int maxLines)
{
  int total = strlen(text);
  int count = 0;
  int end = total;
  while(end > 0 && count < maxLines)
  {
    // Longest tail of text[0..end) that fits, broken at a space when possible
    int start = end;
    char tmp[CwDecoder::TEXT_MAX + 1];
    while(start > 0)
    {
      int l = end - start + 1;
      memcpy(tmp, text + start - 1, l);
      tmp[l] = '\0';
      if(spr.textWidth(tmp, font) > width) break;
      start--;
    }
    if(start > 0)
    {
      int sp = start;
      while(sp < end && text[sp] != ' ') sp++;
      if(sp < end) start = sp + 1;
    }
    for(int i = count ; i > 0 ; i--) { lines[i] = lines[i - 1]; len[i] = len[i - 1]; }
    lines[0] = text + start;
    len[0] = end - start;
    count++;
    end = start;
    while(end > 0 && text[end - 1] == ' ') end--;
  }
  return(count);
}

static void drawLines(int x, int y, int width, int lineH, int maxLines, uint16_t old, uint16_t last)
{
  const lgfx::IFont *font = uiFont(false);
  const char *lines[6];
  int len[6];
  int n = wrapLines(shownText, font, width, lines, len, maxLines);
  spr.setTextDatum(TL_DATUM);
  for(int i = 0 ; i < n ; i++)
  {
    char buf[CwDecoder::TEXT_MAX + 2];
    memcpy(buf, lines[i], len[i]);
    buf[len[i]] = '\0';
    if(i == n - 1) strcat(buf, "_");
    spr.setTextColor(i == n - 1 ? last : old);
    spr.drawString(buf, x, y + (maxLines - n + i) * lineH, font);
  }
}

static const char *waitReason()
{
  if(wifiOn() && !(pageOpen() && wifiInUse()))
    return(pageOpen() ? "Pausing Wi-Fi..." : "Wi-Fi on: open CW Decoder");
  if(!adc) return("Audio input not available");
  return(nullptr);
}

// Strip on the normal screen, in place of the tuning scale
void drawCwStrip()
{
  // Speed, level and key on the right, above the text
  spr.fillRoundRect(88, 103, 231, 26, 8, CW_NAVY);
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(0xFFFF);
  spr.drawString("CW", 96, 116, uiFont(true));
  char wpm[12];
  snprintf(wpm, sizeof(wpm), "%d WPM", shownWpm);
  spr.setTextColor(CW_YELLOW);
  spr.drawString(sampling ? wpm : "-- WPM", 124, 116, uiFont(true));
  levelBar(196, 112, 96, 8);
  spr.fillCircle(306, 116, 5, sampling && shownKey ? CW_GREEN : CW_TRACK);

  // Two lines of text across the bottom
  spr.fillRoundRect(0, 131, 320, 39, 8, CW_NAVY);
  const char *why = waitReason();
  if(why)
  {
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(CW_MUTED);
    spr.drawString(why, 160, 150, uiFont(true));
  }
  else drawLines(8, 133, 304, 18, 2, CW_TEXT, 0xFFFF);
}

// Full-screen page
void drawCwPage()
{
  spr.fillSprite(CW_DEEP);
  spr.fillRect(0, 0, 320, 30, CW_NAVY);
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(0xFFFF);
  spr.drawString("CW decoder", 10, 15, uiFont(false));
  spr.setTextColor(CW_MUTED);
  char buf[32];
  snprintf(buf, sizeof(buf), "%s  %s", bandModeDesc[currentMode], getCurrentBandwidth()->desc);
  spr.drawString(buf, 112, 15, uiFont(true));

  // Frequency in kHz, as on the main screen
  snprintf(buf, sizeof(buf), "%lu.%03lu", (unsigned long)(currentFrequency / 1000), (unsigned long)(currentFrequency % 1000));
  spr.setTextDatum(MR_DATUM);
  spr.setTextColor(CW_YELLOW);
  spr.drawString(buf, 310, 15, &lgfx::fonts::FreeSansBold12pt7b);

  // Speed, tone, level and key
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(0xFFFF);
  snprintf(buf, sizeof(buf), "%d WPM", shownWpm);
  spr.drawString(sampling ? buf : "-- WPM", 10, 44, uiFont(false));
  spr.setTextColor(CW_MUTED);
  snprintf(buf, sizeof(buf), "Tone %d Hz%s", (int)decoder.getTone(), toneFound ? "" : "?");
  spr.drawString(buf, 86, 44, uiFont(true));
  levelBar(190, 39, 90, 10);
  spr.fillCircle(298, 44, 6, sampling && shownKey ? CW_GREEN : CW_TRACK);
  spr.drawFastHLine(10, 58, 300, CW_TRACK);

  const char *why = waitReason();
  if(why)
  {
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(CW_MUTED);
    spr.drawString(why, 160, 108, uiFont(false));
  }
  else if(sampling && audioLevel < 3)
  {
    // Input check: almost nothing on GPIO11
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(CW_YELLOW);
    spr.drawString("No audio on the decoder input", 160, 100, uiFont(false));
    spr.setTextColor(CW_MUTED);
    spr.drawString("Volume up, unplug headphones", 160, 122, uiFont(true));
  }
  else drawLines(10, 64, 300, 22, 4, CW_TEXT, 0xFFFF);

  // Footer: raw input level for the hardware check, and the controls
  spr.setTextDatum(BL_DATUM);
  spr.setTextColor(CW_MUTED);
  snprintf(buf, sizeof(buf), "%s  In %u", getCurrentBandwidth()->desc, (unsigned)audioLevel);
  spr.drawString(buf, 6, 168, uiFont(true));
  spr.setTextDatum(BR_DATUM);
  spr.drawString("Push+turn: fine  Click: filter", 314, 168, uiFont(true));
  spr.pushSprite(0, 0);
}

//
// R6: Web Control: the CW tone placed by hand on the waterfall (the note
// finder rests for a minute), and the spectrum of the filter's passband
//
int cwTone() { return((int)decoder.getTone()); }

// R6: back to finding the note by itself (after the radio was tuned onto a signal)
void cwToneAuto() { toneManualUntil = 0; toneAuto = true; }

void cwSetTone(int hz)
{
  if(hz < 200 || hz > 1600 || !lock) return;
  toneManualUntil = millis() + 60000;
  toneAuto = false;
  toneFound = hz;
  xSemaphoreTake(lock, portMAX_DELAY);
  decoder.setTone(hz);
  xSemaphoreGive(lock);
}

bool cwWebSpec(String &j)
{
  int lo = toneLo, hi = toneHi;
  int nb = (hi - lo) / 20 + 1;
  if(nb > 64) nb = 64;
  float mx = 0, mn = 1e30f;
  for(int b = 0 ; b < nb ; b++) { float v = log10f(tonePow[b] + 1); if(v > mx) mx = v; if(v < mn) mn = v; }
  j = "{\"sp\":{\"lo\":"; j += lo; j += ",\"hi\":"; j += lo + (nb - 1) * 20; j += ",\"v\":[";
  for(int b = 0 ; b < nb ; b++)
  {
    float v = log10f(tonePow[b] + 1);
    if(b) j += ',';
    j += mx > mn ? (int)((v - mn) * 255 / (mx - mn)) : 0;
  }
  j += "]},\"tn\":"; j += (int)decoder.getTone(); j += ",\"ta\":"; j += toneAuto ? 1 : 0; j += '}';
  return(nb > 1);
}
