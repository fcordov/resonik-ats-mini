// RESONIK R3: FT8 decoder page.
//
// The V4B board wires the speaker line to GPIO11. While the page is open the
// CW decoder's sampler (CwAudio.cpp, core 0) reads it at 6 kHz (R5; was 12) into a ring
// in PSRAM; a worker task here feeds Ft8Rx.h, cuts the audio at the UTC
// 15 second slot edges and decodes each slot while the next one is coming in.
// The main loop only draws. Turning the knob past 10 m goes on to the FT4
// frequencies, with 7.5 second slots.
//
// Without a clock (R3) the page still decodes: it runs on the radio's own
// timer and looks for the band's slot edges itself. While searching it moves
// its windows by 3 s (FT8) or 1.2 s (FT4) after each empty slot, so within a
// minute or so a window lines up with the stations. The first decode tells
// it where the real edge is, and from then on it stays locked to the
// signals, refining the edge a little with every slot that decodes. Like the CW page, the page pauses Wi-Fi (ADC2 is
// shared with the Wi-Fi radio) and gives it back on leaving.
//
// On opening, the page saves the radio set-up, tunes the FT8 dial frequency
// of the band in use (or 40 m) in USB 3.0k, mutes the speaker amplifier (the
// ADC can be heard on it and FT8 tones are not for listening), sets the line
// level the ADC needs and runs the CPU at 240 MHz for the decoder. Leaving
// puts all of it back. The knob steps through the FT8 bands.
//
// The approach follows the epiHATR ats-mini fork, which first decoded FT8 on
// this radio with ft8_lib (Karlis Goba) and KISS FFT (Mark Borgerding).

#include "Common.h"
#include "Themes.h"
#include "Utils.h"
#include "Menu.h"
#include "Draw.h"
#include "CwAudio.h"
#include "Ft8.h"
#include "Ft8Rx.h"
#include "Resonik.h"
#include "Locator.h"
#include "PskReporter.h"
#include "Wspr.h"
#include "WsprNet.h"

#include <sys/time.h>
#include <esp_heap_caps.h>
#include <freertos/semphr.h>

#define RING_SAMPLES  (Ft8Rx::FS_MAX * 8)   // 8 s of audio at 12 kHz, 16 s at 6 kHz: room for a slow decode
#define LINE_VOLUME   50                // SI4732 volume while decoding (speaker is off)
#define LOG_MAX       30                // Decoded messages kept
#define WF_W          320               // Waterfall on screen: 200..2900 Hz
#define WF_H          36                // Rows, one per FT8 symbol (0.16 s)

static Ft8Rx ft8;
static int16_t *ring = nullptr;
static SemaphoreHandle_t lock = nullptr;
static TaskHandle_t worker = nullptr;

static bool pageActive = false;           // Main loop: the page is set up
static volatile bool running = false;     // The worker should process audio
static volatile uint32_t generation = 0;  // Bumped on every start and band change
static uint32_t cpuSaved = 0;
static int channel = 2;                   // 40 m until a band says otherwise
static bool wsprMode = false;             // R11: the page was opened as WSPR (its own channels), not as FT8/FT4/FT2
static int collectChannel = 2;            // R10: the channel the slot being collected is heard on
static int wantChannel = -1;              // R5: channel asked for from Web Control
static volatile int wantKind = 0;         // Protocol of the channel (0 FT8, 1 FT4, 2 FT2); the worker switches
static volatile int wantRate = Ft8Rx::FS;  // R5: sample rate (Decoder Audio setting); the worker switches

// Timing without a clock: our timer plus an offset found from the signals
static Ft8Sync slotSync;

#ifdef RESONIK_DIAG
// Test builds: the audio of the last whole slot is kept (PSRAM) for download
// as /ft8.wav after the page is closed, with the sample rate measured
// against the CPU timer, so a slot that does not decode can be checked on a
// computer. Two buffers: one filling, one done.
#define CAP_MAX (Ft8Rx::FS_MAX * 16)
static int16_t *capBuf[2] = { nullptr, nullptr };
static uint32_t capN[2] = { 0, 0 };
static int capFill = 0;
static volatile bool capHave = false;
static int64_t capStartMs = 0, capDoneStartMs = 0;
static uint32_t capDoneRate = 0, capDoneRestarts = 0;
static int capDoneDecoded = -1;
static int64_t rateUs = 0;
static uint32_t rateWritten = 0, rateNow = 0, restartsAtEdge = 0;
static int capDoneKind = 0;

static void capPush(const int16_t *s, uint32_t n)
{
  if(!capBuf[0])
  {
    capBuf[0] = (int16_t *)heap_caps_malloc(CAP_MAX * 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    capBuf[1] = (int16_t *)heap_caps_malloc(CAP_MAX * 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if(!capBuf[0] || !capBuf[1]) return;
  }
  uint32_t room = CAP_MAX - capN[capFill];
  if(n > room) n = room;
  memcpy(capBuf[capFill] + capN[capFill], s, n * 2);
  capN[capFill] += n;
}

// At a slot edge: the slot just collected becomes the one kept
static void capEdge(int64_t slotStartMs, bool whole)
{
  int64_t us = esp_timer_get_time();
  uint32_t w = audioFt8Written();
  if(rateUs && us > rateUs) rateNow = (uint32_t)((uint64_t)(w - rateWritten) * 1000000ULL / (uint64_t)(us - rateUs));
  rateUs = us; rateWritten = w;
  if(whole && capBuf[0] && capN[capFill])
  {
    capDoneStartMs = capStartMs;
    capDoneRate = rateNow;
    capDoneRestarts = audioTimingRestarts() - restartsAtEdge;
    capDoneKind = ft8.kind();
    capDoneDecoded = -1;
    capFill ^= 1;
    capHave = true;
  }
  restartsAtEdge = audioTimingRestarts();
  capN[capFill] = 0;
  capStartMs = slotStartMs;
}

// Web: the kept slot as a 16-bit mono WAV, and a line about it
bool ft8CaptureGet(const int16_t **data, uint32_t *n, char *info, size_t infoSize)
{
  if(!capHave || running) return(false);
  int d = capFill ^ 1;
  *data = capBuf[d];
  *n = capN[d];
  time_t t = (time_t)(capDoneStartMs / 1000);
  struct tm tm;
  gmtime_r(&t, &tm);
  snprintf(info, infoSize, "%s slot %02d%02d%02d UTC%s, %lu samples, measured %lu Hz, %lu restarts, %d decoded",
    capDoneKind == 2 ? "FT2" : capDoneKind ? "FT4" : "FT8", tm.tm_hour, tm.tm_min, tm.tm_sec, clockAvailable() ? "" : " (no clock)",
    (unsigned long)*n, (unsigned long)capDoneRate, (unsigned long)capDoneRestarts, capDoneDecoded);
  return(true);
}
#else
static inline void capPush(const int16_t *, uint32_t) {}
static inline void capEdge(int64_t, bool) {}
bool ft8CaptureGet(const int16_t **, uint32_t *, char *, size_t) { return(false); }
#endif

// Milliseconds on the time line the slots are cut from. R6: with a clock the
// decoded signals still fine-tune it (offsetMs), as WSJT-X users watch DT.
static bool slotUsesClock = false;     // Chosen when the page opens
static uint8_t emptySlots = 0;         // Slots in a row with nothing decoded
static volatile int16_t lastDtMs = 0;  // Median DT - 0.5 s of the last decoded slot
static volatile bool haveDt = false;

static int64_t slotClockMs()
{
  if(slotUsesClock)
  {
    struct timeval tv;
    gettimeofday(&tv, nullptr);
    return((int64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000 + slotSync.offsetMs);
  }
  return((int64_t)millis() + slotSync.offsetMs);
}

// After a slot without a clock: line up with the stations heard, or move on
static void syncAfterSlot(const Ft8Rx::Msg *found, int n)
{
  if(n > 0)
  {
    lastDtMs = (int16_t)Ft8Rx::edgeCorrectionMs(found, n);
    haveDt = true;
    emptySlots = 0;
  }
  else if(emptySlots < 255) emptySlots++;

  if(slotSync.state == Ft8Sync::UTC)
  {
    // R6: the clock is only a starting point. Signals heard pull the slot
    // edges onto the band (half the error each slot, ignoring under 0.1 s), so
    // a clock that is off by a second or two still decodes.
    if(n > 0)
    {
      int32_t fix = lastDtMs / 2;
      if(fix > -100 && fix < 100) fix = 0;
      if(fix) { slotSync.offsetMs -= fix; generation++; }
      return;
    }
    // Eight slots without a single decode while the clock is trusted: the
    // clock may be far off, so search the band as without a clock (the band
    // may also just be quiet; the search costs nothing then)
    if(emptySlots >= 8) { slotSync.state = Ft8Sync::SEARCH; emptySlots = 0; }
    else return;
  }
  if(slotSync.afterSlot<Ft8Rx::Msg, Ft8Rx::edgeCorrectionMs>(found, n, ft8.kind()))
    generation++;                         // Start again on the moved edge
}

// R6: for the page and the browser: the slot edge correction in ms, the last
// median DT error, and whether the slots follow the clock
int32_t ft8ClockOffsetMs() { return(slotSync.offsetMs); }
bool ft8LastDt(int16_t *ms) { if(haveDt) *ms = lastDtMs; return(haveDt); }

// Shared with the worker (under lock)
typedef struct
{
  Ft8Rx::Msg m;
  uint32_t slot;        // Slot number (UTC seconds / 15) it was heard in
} LogEntry;

static LogEntry logBuf[LOG_MAX];
static int logCount = 0;
static uint8_t wf[WF_H][WF_W];
static int wfHead = 0;                    // Next row to write
static int wfCount = 0;
static volatile bool collecting = false;  // Inside a slot that will be decoded
static volatile int lastDecoded = -1;     // Messages in the last slot, -1 before the first
static volatile uint32_t lastDecodeMs = 0;
static volatile uint32_t changes = 0;     // Bumped when anything on the page changed
static volatile uint32_t batchSerial = 0; // R5: bumped on every decoded slot (browser)
static int batchCount = 0;

//
// Worker
//

static void addRow()
{
  const uint8_t *row = ft8.lastRow();
  if(!row) return;
  int bins = ft8.bins();

  // Shown against the noise of the row (its median), so the picture does
  // not depend on the input level: noise dark, a signal 10 dB up bright
  uint16_t hist[256] = { 0 };
  for(int b = 0 ; b < bins ; b++) hist[row[b]]++;
  int median = 0;
  for(int acc = 0 ; median < 255 && (acc += hist[median]) * 2 < bins ; median++);

  uint8_t line[WF_W];
  for(int x = 0 ; x < WF_W ; x++)
  {
    int b0 = x * bins / WF_W, b1 = (x + 1) * bins / WF_W;
    int v = 0;
    for(int b = b0 ; b < b1 || b == b0 ; b++) if(row[b] > v) v = row[b];
    // Waterfall units are half dB
    v = 56 + (v - median) * 3;
    line[x] = v < 0 ? 0 : v > 255 ? 255 : v;
  }
  xSemaphoreTake(lock, portMAX_DELAY);
  memcpy(wf[wfHead], line, WF_W);
  wfHead = (wfHead + 1) % WF_H;
  if(wfCount < WF_H) wfCount++;
  changes++;
  xSemaphoreGive(lock);
}

// Feed the ring from *pos up to end
static void feed(uint32_t *pos, uint32_t end)
{
  if((int32_t)(end - *pos) <= 0) { if((int32_t)(end - *pos) < 0) *pos = end; return; }
  // Fell too far behind: skip ahead (the slot will not decode, the next will)
  if(end - *pos > RING_SAMPLES - Ft8Rx::FS_MAX) *pos = end - (RING_SAMPLES - Ft8Rx::FS_MAX);
  while(*pos != end)
  {
    uint32_t idx = *pos % RING_SAMPLES;
    uint32_t n = end - *pos;
    if(n > RING_SAMPLES - idx) n = RING_SAMPLES - idx;
    if(n > 480) n = 480;
    capPush(ring + idx, n);
    if(ft8.push(ring + idx, n)) addRow();
    *pos += n;
  }
}

//
// RESONIK R11: WSPR. Windows are two minutes, from the even minute; the
// buffer of a window starts 1 s before it (Wspr.h). Decoding is done by a task
// of Wspr.cpp, which reports here.
//
#define WSPR_WINDOW_MS   120000
static uint32_t wsprWindowsSinceSend = 0;       // Windows collected since the last pause for a send
static volatile bool wsprPauseWanted = false;   // Worker -> page: the next window is skipped for a Wi-Fi send
static uint32_t wsprLastDialHz = 0;
static volatile uint32_t inFt8 = 0, inWspr = 0;    // R11: messages decoded since power on, for the footer

static void wsprSpots(const Wspr::Spot *sp, int n, uint32_t windowStart, uint32_t dialHz)
{
  if(!lock) return;
  static Ft8Rx::Msg found[LOG_MAX];
  int k = n < LOG_MAX ? n : LOG_MAX;
  for(int i = 0 ; i < k ; i++)
  {
    snprintf(found[i].text, sizeof(found[i].text), "%s %s %d", sp[i].call, sp[i].grid, sp[i].dbm);
    found[i].snr = (int8_t)sp[i].snr;
    found[i].freq = (uint16_t)lroundf(sp[i].freq);
    found[i].dt = sp[i].dt;
  }
  // Strongest first
  for(int i = 1 ; i < k ; i++)
    for(int j = i ; j > 0 && found[j].snr > found[j - 1].snr ; j--) { Ft8Rx::Msg tmp = found[j]; found[j] = found[j - 1]; found[j - 1] = tmp; }
  uint32_t slot = (windowStart + 1) / (WSPR_WINDOW_MS / 1000);
  xSemaphoreTake(lock, portMAX_DELAY);
  int keep = logCount + k > LOG_MAX ? LOG_MAX - k : logCount;
  if(keep < 0) keep = 0;
  memmove(logBuf + k, logBuf, keep * sizeof(LogEntry));
  for(int i = 0 ; i < k ; i++) { logBuf[i].m = found[i]; logBuf[i].slot = slot; }
  logCount = keep + k > LOG_MAX ? LOG_MAX : keep + k;
  lastDecoded = k;
  batchCount = k;
  batchSerial++;
  changes++;
  xSemaphoreGive(lock);
  inWspr = inWspr + n;
  for(int i = 0 ; i < n ; i++)
    wsprNetAdd(sp[i].call, sp[i].grid, sp[i].dbm, sp[i].drift, sp[i].snr, sp[i].dt, sp[i].freq, windowStart, dialHz);
}

// Audio of the ring into the WSPR front end
static void wsprFeedRing(uint32_t *pos, uint32_t end)
{
  if((int32_t)(end - *pos) <= 0) { if((int32_t)(end - *pos) < 0) *pos = end; return; }
  if(end - *pos > RING_SAMPLES - Ft8Rx::FS_MAX) *pos = end - (RING_SAMPLES - Ft8Rx::FS_MAX);
  while(*pos != end)
  {
    uint32_t idx = *pos % RING_SAMPLES;
    uint32_t n = end - *pos;
    if(n > RING_SAMPLES - idx) n = RING_SAMPLES - idx;
    if(n > 480) n = 480;
    wsprFeed(ring + idx, n);
    *pos += n;
  }
}

// One round of the worker for a WSPR channel. The collection of window W
// runs from W * 120 s - 1 s to W * 120 s + 119 s of UTC.
static void wsprStep(uint32_t *gen, uint32_t *pos, int64_t *win, uint32_t written)
{
  if(!slotUsesClock) { *gen = generation; *pos = written; collecting = false; return; }   // Needs the clock
  int64_t ms = slotClockMs() + 1000;
  int64_t now = ms / WSPR_WINDOW_MS;
  uint32_t msIn = (uint32_t)(ms % WSPR_WINDOW_MS);
  if(*gen != generation)
  {
    // Started, or the band changed: this window can only be collected from now on
    *gen = generation;
    *pos = written;
    *win = now;
    collectChannel = channel;
    collecting = msIn < 500;
    wsprBegin(collecting);
    return;
  }
  if(now != *win)
  {
    uint32_t back = msIn * (wantRate / 1000);
    uint32_t edge = back < written ? written - back : 0;
    if((int32_t)(edge - *pos) < 0) edge = *pos;
    wsprFeedRing(pos, edge);
    int decChannel = collectChannel;
    uint32_t start = (uint32_t)(*win * (WSPR_WINDOW_MS / 1000));           // The even minute, as wsprnet.org wants it
    bool had = collecting;
    wsprWindowDone(start, ft8ChannelFreq(decChannel));
    *win = now;
    collectChannel = channel;
    collecting = true;
    wsprBegin(true);
    if(had) wsprWindowsSinceSend++;
    // Live: with spots waiting after four windows, the next one is given to Wi-Fi
    if(wsprNetBreakWanted() && wsprWindowsSinceSend >= 4) wsprPauseWanted = true;
    written = audioFt8Written();
  }
  wsprFeedRing(pos, written);
  // A waterfall row now and then
  uint8_t row[WF_W];
  if(wsprWaterfallRow(row, WF_W))
  {
    xSemaphoreTake(lock, portMAX_DELAY);
    memcpy(wf[wfHead], row, WF_W);
    wfHead = (wfHead + 1) % WF_H;
    if(wfCount < WF_H) wfCount++;
    xSemaphoreGive(lock);
  }
}

static void decodeSlot(uint32_t slot, int ch, uint32_t gen)
{
  static Ft8Rx::Msg found[LOG_MAX];
  uint32_t t = millis();
  int n = ft8.decode(found, LOG_MAX);
  t = millis() - t;
  syncAfterSlot(found, n);

  // Strongest first
  for(int i = 1 ; i < n ; i++)
    for(int j = i ; j > 0 && found[j].snr > found[j - 1].snr ; j--)
    {
      Ft8Rx::Msg tmp = found[j]; found[j] = found[j - 1]; found[j - 1] = tmp;
    }

  xSemaphoreTake(lock, portMAX_DELAY);
  // Newest slot on top: move the older entries down
  int keep = logCount + n > LOG_MAX ? LOG_MAX - n : logCount;
  if(keep < 0) keep = 0;
  memmove(logBuf + n, logBuf, keep * sizeof(LogEntry));
  for(int i = 0 ; i < n && i < LOG_MAX ; i++) { logBuf[i].m = found[i]; logBuf[i].slot = slot; }
  logCount = keep + n > LOG_MAX ? LOG_MAX : keep + n;
  lastDecoded = n;
  inFt8 = inFt8 + n;
  batchCount = n < LOG_MAX ? n : LOG_MAX;
  batchSerial++;
  lastDecodeMs = t;
#ifdef RESONIK_DIAG
  capDoneDecoded = n;
#endif
  changes++;
  xSemaphoreGive(lock);

  // R10: PSK Reporter. Only slots cut by a real clock, and only if the band
  // was not changed while this slot was being decoded; the time is when the
  // transmissions began (the slot edge), the dial frequency that of the
  // channel the slot was heard on
  if(slotUsesClock && gen == generation && ft8ChannelKind(ch) < 2)
  {
    uint32_t t0 = (uint32_t)(((uint64_t)slot * (uint64_t)ft8.slotMs()) / 1000);
    for(int i = 0 ; i < n ; i++)
      pskAddDecode(found[i].text, found[i].snr, found[i].freq, ft8ChannelFreq(ch), ft8ChannelKind(ch), ch, t0);
  }
}

static void work(void *)
{
  uint32_t gen = 0;
  uint32_t pos = 0;
  int64_t slot = -1;

  for(;;)
  {
    if(!running)
    {
      collecting = false;
      ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(200));
      gen = generation - 1;
      continue;
    }

    uint32_t written = audioFt8Written();

    if(wantKind == 3)                                   // R11: WSPR has its own windows
    {
      wsprStep(&gen, &pos, &slot, written);
      vTaskDelay(pdMS_TO_TICKS(40));
      continue;
    }

    if(gen != generation && (ft8.kind() != wantKind || ft8.rate() != wantRate) && !ft8.begin(wantKind, wantRate))
    {
      // Out of memory switching protocol: try again shortly
      vTaskDelay(pdMS_TO_TICKS(200));
      continue;
    }
    const int64_t slotMs = ft8.slotMs();
    int64_t ms = slotClockMs();
    int64_t now = ms / slotMs;
    uint32_t msInSlot = (uint32_t)(ms % slotMs);

    if(gen != generation)
    {
      // Started, or the band changed: wait for the next slot edge
      gen = generation;
      pos = written;
      slot = now;
      ft8.reset();
      collecting = msInSlot < 500;
      collectChannel = channel;
      capEdge(now * slotMs, false);
    }
    else if(now != slot)
    {
      // Slot edge: the sample that matches it, by the clock
      uint32_t back = msInSlot * (ft8.rate() / 1000);
      uint32_t edge = back < written ? written - back : 0;
      if((int32_t)(edge - pos) < 0) edge = pos;
      feed(&pos, edge);
      bool decode = collecting;
      int decChannel = collectChannel;        // R10
      capEdge(now * slotMs, decode);
      // Next slot starts at the edge
      uint32_t heard = (uint32_t)slot;
      slot = now;
      collecting = true;
      collectChannel = channel;
      if(decode) decodeSlot(heard, decChannel, gen);
      ft8.reset();
      // Audio of the new slot that came in while decoding
      written = audioFt8Written();
    }

    feed(&pos, written);
    vTaskDelay(pdMS_TO_TICKS(40));
  }
}

//
// Page
//

// Some boards take the decoder input before the speaker amplifier, others
// after it (the audio tap of the V4B). With the amplifier off the second kind
// gets nothing, so the page starts with it off and switches it on if the
// input stays silent; that holds until the radio is switched off.
static bool ampNeeded = false;
static uint32_t openedAt = 0;
static bool pskPause = false;               // R10: decoding paused while PSK Reporter spots are sent
static uint32_t pskPauseAt = 0, pskPauseEnd = 0;

static void audioForFt8()
{
  // Speaker amplifier off unless the input needs it, line level up for the ADC
  if(PIN_AMP_EN >= 0) digitalWrite(PIN_AMP_EN, ampNeeded ? HIGH : LOW);
  if(audioClamp) digitalWrite(AUDIO_MUTE, LOW);
  rx.setAudioMute(false);
  rx.setVolume(LINE_VOLUME);
}

static void audioRestore()
{
  rx.setVolume(volume);
  bool muted = muteOn(MUTE_MAIN) || muteOn(MUTE_SQUELCH);
  if(muted)
  {
    if(audioClamp) digitalWrite(AUDIO_MUTE, HIGH);
    rx.setAudioMute(true);
  }
  if(PIN_AMP_EN >= 0 && !(muted && !audioClamp)) digitalWrite(PIN_AMP_EN, HIGH);
}

static bool start()
{
  if(!lock) lock = xSemaphoreCreateMutex();
  if(!ring) ring = (int16_t *)heap_caps_malloc(RING_SAMPLES * sizeof(int16_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  // R5: the channel Web Control asked for, else the one of the band in use
  int ch = wantChannel >= 0 ? wantChannel : wsprMode ? ft8WsprChannelOfCurrent() : ft8ChannelOfCurrent();
  wantChannel = -1;
  if(ch >= 0) channel = ch;
  // R11: each page keeps to its own channels
  if((ft8ChannelKind(channel) == 3) != wsprMode)
    for(int i = 0 ; i < ft8ChannelCount() ; i++) if((ft8ChannelKind(i) == 3) == wsprMode) { channel = i; break; }
  wantKind = ft8ChannelKind(channel);
  wantRate = decoderSampleRate();
  if(!ring || !ft8.begin(wantKind == 3 ? 0 : wantKind, wantRate))
  {
    statusShow("FT8", "Not enough memory");
    return(false);
  }
  if(wantKind == 3 && !wsprOpen(wantRate, wsprSpots))        // R11
  {
    statusShow("WSPR", "Not enough memory");
    return(false);
  }
  wsprPauseWanted = false;
  wsprWindowsSinceSend = 0;
  if(!worker) xTaskCreatePinnedToCore(work, "ft8", 12288, nullptr, 1, &worker, 1);

  ft8SaveRadio();
  ft8SelectChannel(channel);
  audioForFt8();

  cpuSaved = getCpuFrequencyMhz();
  if(cpuSaved < 240) setCpuFrequencyMhz(240);

  xSemaphoreTake(lock, portMAX_DELAY);
  wfHead = wfCount = 0;
  lastDecoded = -1;
  xSemaphoreGive(lock);
  slotUsesClock = clockAvailable();
  slotSync.state = slotUsesClock ? Ft8Sync::UTC : Ft8Sync::SEARCH;
  slotSync.offsetMs = 0;
  emptySlots = 0;
  haveDt = false;
  netQuickTimeCheck();   // R6: fresh time before the page switches Wi-Fi off
  pskNotice(slotUsesClock);   // R10: say if PSK Reporter will not get spots

  pskPause = false;
  pskBreak(false);
  audioFt8Ring(ring, RING_SAMPLES, wantRate);
  openedAt = millis();
  generation++;
  running = true;
  xTaskNotifyGive(worker);
  return(true);
}

static bool stopKeepHere = false;   // R6: closed because FM was chosen: stay there

static void stop()
{
  running = false;
  pskPause = false;
  pskBreak(false);
  audioFt8Ring(nullptr, 0);
  if(cpuSaved && cpuSaved < 240) setCpuFrequencyMhz(cpuSaved);
  cpuSaved = 0;
  if(stopKeepHere) ft8RestoreRadioKeepHere(); else ft8RestoreRadio();
  stopKeepHere = false;
  audioRestore();
}

int ft8SampleRate() { return(wantRate); }

void ft8PageOpen()
{
  wsprMode = false;
  currentCmd = CMD_FT8;
}

// R11: the same page on the WSPR channels
void wsprPageOpen()
{
  wsprMode = true;
  currentCmd = CMD_FT8;
}

// The page goes to another FT8 or FT4 channel
static void hopReset();

static void goChannel(int ch)
{
  hopReset();
  // R11: WSPR needs its buffers (about 0.6 MB of PSRAM, once)
  if(ft8ChannelKind(ch) == 3 && !wsprOpen(wantRate, wsprSpots))
  {
    statusShow("WSPR", "Not enough memory");
    return;
  }
  wsprPauseWanted = false;
  wsprWindowsSinceSend = 0;
  wsprMode = ft8ChannelKind(ch) == 3;
  channel = ch;
  int wasKind = wantKind;
  wantKind = ft8ChannelKind(channel);
  ft8SelectChannel(channel);
  audioForFt8();
  // Without a clock the edges found hold on every band: FT8 edges (every
  // 15 s) are FT4 edges too, but FT4 edges (every 7.5 s) may be half an FT8
  // slot off, so going from FT4 to FT8 looks for them again
  if(slotSync.state == Ft8Sync::LOCKED && wasKind > wantKind) slotSync.state = Ft8Sync::SEARCH;
  // The list and the waterfall belong to the band that was left
  xSemaphoreTake(lock, portMAX_DELAY);
  wfHead = wfCount = 0;
  logCount = 0;
  lastDecoded = -1;
  xSemaphoreGive(lock);
  generation++;
}

void ft8Turn(int16_t enc)
{
  if(!pageActive || !enc) return;
  int n = ft8ChannelCount();
  // R11: only the channels of this page (FT8, FT4 and FT2, or WSPR)
  int ch = channel;
  for(int i = 0 ; i < n ; i++)
  {
    ch = (ch + (enc > 0 ? 1 : -1) + n) % n;
    if((ft8ChannelKind(ch) == 3) == wsprMode) break;
  }
  if(ch != channel) goChannel(ch);
}

// RESONIK R5: Web Control starts the page on a channel, or changes channel
void ft8WebOpen(int ch)
{
  if(ch < 0 || ch >= ft8ChannelCount()) return;
  if(pageActive) { if(ch != channel) goChannel(ch); return; }
  wantChannel = ch;
  wsprMode = ft8ChannelKind(ch) == 3;
  currentCmd = CMD_FT8;
}

// Channel the page is decoding, -1 while it is closed
int ft8WebChannel() { return(pageActive ? channel : -1); }

// RESONIK R5: the newest slot's messages for the browser, once each:
// {"dec":{"m":"FT8","slot":N,"r":[[snr,hz,"text"],...]}}; false when none new
bool ft8WebBatch(uint32_t *seen, String &j)
{
  if(!lock || *seen == batchSerial) return(false);
  xSemaphoreTake(lock, portMAX_DELAY);
  *seen = batchSerial;
  j = "{\"dec\":{\"m\":\"";
  j += wantKind == 3 ? "WSPR" : wantKind == 2 ? "FT2" : wantKind ? "FT4" : "FT8";
  j += "\",\"k\":";
  j += wantRate / 2000;
  j += ",\"slot\":";
  j += batchCount ? logBuf[0].slot : 0;
  j += ",\"r\":[";
  for(int i = 0; i < batchCount && i < logCount; i++)
  {
    if(i) j += ',';
    j += '['; j += logBuf[i].m.snr; j += ','; j += logBuf[i].m.freq; j += ",\"";
    for(const char *c = logBuf[i].m.text; *c; c++) if(*c != '"' && *c != '\\') j += *c;
    j += "\"]";
  }
  j += "]}}";
  xSemaphoreGive(lock);
  return(true);
}

// RESONIK R5: the newest waterfall row, 80 values, for the browser
bool ft8WebRow(uint32_t *seen, String &j)
{
  if(!lock || *seen == (uint32_t)changes || !wfCount) return(false);
  *seen = changes;
  xSemaphoreTake(lock, portMAX_DELAY);
  const uint8_t *row = wf[(wfHead + WF_H - 1) % WF_H];
  j = "{\"sp\":{\"lo\":200,\"hi\":2900,\"v\":[";
  for(int x = 0; x < 80; x++) { if(x) j += ','; j += row[x * WF_W / 80]; }
  j += "]}}";
  xSemaphoreGive(lock);
  return(true);
}

void ft8Clear()
{
  if(!lock) return;
  xSemaphoreTake(lock, portMAX_DELAY);
  logCount = 0;
  changes++;
  xSemaphoreGive(lock);
}

//
// R6: Hop. With FT8 Hop on, a channel that decodes fewer than three messages
// in eight slots (two minutes of FT8, one of FT4) gives way to the next one of
// the same kind whose band is not rated Poor by hamqsl.com for day or night
// at your locator (or by the clock without a locator). The radio stays where
// stations are heard.
//
uint8_t ft8HopIdx = 0;                     // Setting: 0 Off, 1 On
static uint8_t hopCounts[8];
static int hopSlots = 0;

static int hopGroup(int ch)
{
  uint32_t f = ft8ChannelFreq(ch);
  return(f < 8000000 ? 0 : f < 15000000 ? 1 : f < 22000000 ? 2 : 3);   // hamqsl groups
}

static bool hopOpen(int ch)
{
  const PropData *p = propagationData();
  if(!p->valid) return(true);
  bool day;
  float lat, lon;
  time_t now = time(NULL);
  if(clockAvailable() && locToLatLon(qthLocator, &lat, &lon)) day = sunElevation(lat, lon, (uint32_t)now) > -6;
  else
  {
    struct tm tm;
    time_t loc = now + getCurrentUTCOffset() * 15 * 60;
    gmtime_r(&loc, &tm);
    day = tm.tm_hour >= 7 && tm.tm_hour < 18;
  }
  PropCond c = day ? p->day[hopGroup(ch)] : p->night[hopGroup(ch)];
  return(c != PROP_POOR);
}

static void hopReset() { hopSlots = 0; memset(hopCounts, 0, sizeof(hopCounts)); }

static bool hopTick()
{
  static uint32_t seen = 0;
  if(!ft8HopIdx || wantKind == 3) { seen = batchSerial; return(false); }       // R11: WSPR windows are too long to judge a band by
  if(seen == batchSerial) return(false);
  seen = batchSerial;
  int n = lastDecoded < 0 ? 0 : lastDecoded;
  hopCounts[hopSlots % 8] = n > 255 ? 255 : n;
  hopSlots++;
  if(hopSlots < 8) return(false);
  int total = 0;
  for(int i = 0 ; i < 8 ; i++) total += hopCounts[i];
  if(total >= 3) return(false);
  // Next channel of the same kind (FT8 or FT4) on an open band
  int count = ft8ChannelCount(), next = channel;
  int kind = ft8ChannelKind(channel);
  for(int k = 1 ; k < count ; k++)
  {
    int c = (channel + k) % count;
    if(ft8ChannelKind(c) != kind) continue;
    if(!hopOpen(c)) continue;
    next = c;
    break;
  }
  hopReset();
  if(next == channel) return(false);
  goChannel(next);
  return(true);
}

bool ft8Tick()
{
  bool want = currentCmd == CMD_FT8 && !sleepOn();
  if(want && !pageActive)
  {
    pageActive = start();
    if(!pageActive) currentCmd = CMD_NONE;
    return(true);
  }
  if(!want && pageActive)
  {
    pageActive = false;
    stop();
    return(true);
  }
  if(!pageActive) return(false);

  // R6: FM chosen while the page is open (the VHF button in Web Control):
  // FT8 has nothing to do there, so the page closes and the radio stays on FM
  if(currentMode == FM)
  {
    stopKeepHere = true;
    currentCmd = CMD_NONE;
    pageActive = false;
    stop();
    statusShow("FT8 closed", "FM chosen");
    return(true);
  }

  // R10: PSK Reporter "Live". Every ten minutes or so, decoding stops while
  // Wi-Fi comes up (the sampler and Wi-Fi cannot run together), the spots
  // are sent, Wi-Fi goes off again and decoding starts afresh. A few slots
  // are lost each time.
  // R11: on a WSPR channel the pause is a window given up (one in five, with
  // spots waiting) to the WSPRnet send; the worker asks for it at a window edge
  if(!pskPause && (wantKind == 3 ? (wsprPauseWanted && wsprNetBreakWanted()) : pskLiveWanted(slotUsesClock)))
  {
    pskPause = true;
    pskPauseAt = millis();
    running = false;
    wsprPauseWanted = false;
    wsprWindowsSinceSend = 0;
    pskBreak(true);
    return(true);
  }
  if(pskPause)
  {
    uint32_t el = millis() - pskPauseAt;
    if(pskBreakActive())
    {
      // Wi-Fi is coming up, the send runs, Wi-Fi goes off (CwAudio.cpp)
      // The WSPRnet send waits for the window just decoded and posts spot by spot, so it gets longer
      const uint32_t limit = wantKind == 3 ? 175000 : 60000;
      if(el > limit && !pskBreakDone()) { if(wantKind == 3) wsprNetBreakFailed(); else pskBreakFailed(); }   // No network: later
      if(pskBreakDone() || el > limit) { pskBreak(false); pskPauseEnd = millis(); }
      return(true);
    }
    // Over; the sampler runs again once Wi-Fi is off
    if(!audioSampling() && millis() - pskPauseEnd < 30000) return(true);
    pskPause = false;
    openedAt = millis();                  // The level check below starts afresh
    generation++;
    running = true;
    xTaskNotifyGive(worker);
    return(true);
  }

  // R6: band hopping
  if(hopTick()) return(true);

  // R5: Decoder Audio changed (from Web Control) while the page is open:
  // start afresh at the new rate, as on a band change
  if(wantRate != decoderSampleRate())
  {
    wantRate = decoderSampleRate();
    audioFt8Ring(ring, RING_SAMPLES, wantRate);
    xSemaphoreTake(lock, portMAX_DELAY);
    wfHead = wfCount = 0;
    lastDecoded = -1;
    xSemaphoreGive(lock);
    generation++;
  }

  // Silent input with the amplifier off: this board taps after it
  if(!ampNeeded && !pskPause && PIN_AMP_EN >= 0 && millis() - openedAt > 1500 && audioInputLevel() < 2)
  {
    ampNeeded = true;
    audioForFt8();
  }

  // Redraw on news, and every half second for the clock and slot bar
  static uint32_t seen = 0, lastDraw = 0;
  if(changes != seen || millis() - lastDraw >= 500)
  {
    seen = changes;
    lastDraw = millis();
    return(true);
  }
  return(false);
}

//
// Drawing
//

#define FT_RGB(c)  ((uint16_t)((((c) >> 8) & 0xF800) | (((c) >> 5) & 0x07E0) | (((c) >> 3) & 0x001F)))
#define FT_NAVY    FT_RGB(0x073A4B)
#define FT_DEEP    FT_RGB(0x041F29)
#define FT_TRACK   FT_RGB(0x0E4A5E)
#define FT_GREEN   FT_RGB(0x06D7A0)
#define FT_YELLOW  FT_RGB(0xFFD167)
#define FT_PINK    FT_RGB(0xF04770)
#define FT_MUTED   FT_RGB(0x8FB3C0)
#define FT_TEXT    FT_RGB(0xC7DCE3)

// Waterfall colours: deep navy through blue, green and yellow to pink,
// the RESONIK palette
static uint16_t wfColourCalc(uint8_t v)
{
  static const uint8_t stops[][4] =
  {
    { 0,   0x04, 0x1F, 0x29 },
    { 64,  0x07, 0x3A, 0x4B },
    { 112, 0x10, 0x8A, 0xB1 },
    { 144, 0x06, 0xD7, 0xA0 },
    { 180, 0xFF, 0xD1, 0x67 },
    { 220, 0xF0, 0x47, 0x70 },
    { 255, 0xFF, 0xFF, 0xFF },
  };
  int i = 0;
  while(i < 5 && v > stops[i + 1][0]) i++;
  const uint8_t *a = stops[i], *b = stops[i + 1];
  int span = b[0] - a[0];
  int t = span ? (v - a[0]) * 256 / span : 0;
  if(t < 0) t = 0;
  if(t > 256) t = 256;
  uint8_t r = a[1] + ((b[1] - a[1]) * t >> 8);
  uint8_t g = a[2] + ((b[2] - a[2]) * t >> 8);
  uint8_t bl = a[3] + ((b[3] - a[3]) * t >> 8);
  return(spr.color565(r, g, bl));
}

static uint16_t wfColour(uint8_t v)
{
  static uint16_t lut[256];
  static bool built = false;
  if(!built)
  {
    for(int i = 0 ; i < 256 ; i++) lut[i] = wfColourCalc(i);
    built = true;
  }
  return(lut[v]);
}

static int hzToX(int hz)
{
  return((hz - Ft8Rx::F_MIN) * WF_W / (Ft8Rx::F_MAX - Ft8Rx::F_MIN));
}

void drawFt8Page()
{
  char buf[40];
  struct timeval tv;
  gettimeofday(&tv, nullptr);
  const bool ft4 = wantKind != 0;
  const bool wspr = wantKind == 3;                   // R11
  const int slotMs = wspr ? WSPR_WINDOW_MS : wantKind == 2 ? 3750 : ft4 ? 7500 : 15000;
  int64_t ms = slotClockMs();
  int msIn = (int)(ms % slotMs);
  uint32_t slotNow = (uint32_t)(ms / slotMs);

  spr.fillSprite(FT_DEEP);

  // Header: band, dial frequency, UTC
  spr.fillRect(0, 0, 320, 28, FT_NAVY);
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(0xFFFF);
  spr.setTextColor(ft4 ? FT_YELLOW : 0xFFFF);
  spr.drawString(wspr ? "WSPR" : wantKind == 2 ? "FT2" : ft4 ? "FT4" : "FT8", 10, 14, uiFont(false));
  spr.setTextColor(FT_MUTED);
  spr.drawString(ft8ChannelName(channel), wspr ? 58 : 48, 14, uiFont(true));
  if(ft8HopIdx)
  {
    // R6: hopping between the bands that are open
    spr.setTextColor(FT_GREEN);
    spr.drawString("HOP", 48, 23, &lgfx::fonts::Font0);
  }
  snprintf(buf, sizeof(buf), "%lu.%03lu", (unsigned long)(currentFrequency / 1000000), (unsigned long)(currentFrequency / 1000 % 1000));
  spr.setTextColor(FT_YELLOW);
  if(ft4) spr.setTextColor(0xFFFF);
  spr.drawString(buf, 88, 15, &lgfx::fonts::FreeSansBold12pt7b);
  spr.setTextDatum(MR_DATUM);
  if(slotUsesClock && slotSync.state == Ft8Sync::UTC)
  {
    // R6: UTC, or how far the band has pulled the clock (yellow over 0.5 s)
    struct tm tm;
    time_t t = tv.tv_sec;
    gmtime_r(&t, &tm);
    int32_t off = slotSync.offsetMs;
    if(off >= 150 || off <= -150)
      snprintf(buf, sizeof(buf), "%02d:%02d:%02d %+.1fs", tm.tm_hour, tm.tm_min, tm.tm_sec, off / 1000.0f);
    else
      snprintf(buf, sizeof(buf), "%02d:%02d:%02d UTC", tm.tm_hour, tm.tm_min, tm.tm_sec);
    spr.setTextColor(off >= 500 || off <= -500 ? FT_YELLOW : 0xFFFF);
  }
  else if(slotUsesClock)
  {
    // R6: nothing decoded for a while with the clock: searching the band
    bool locked = slotSync.state == Ft8Sync::LOCKED;
    snprintf(buf, sizeof(buf), locked ? "Synced to band" : "Clock off? syncing");
    spr.setTextColor(locked ? FT_GREEN : FT_YELLOW);
  }
  else
  {
    // No clock: say whether the edges are found from the signals yet
    bool locked = slotSync.state == Ft8Sync::LOCKED;
    snprintf(buf, sizeof(buf), locked ? "Synced to band" : "No clock: syncing");
    spr.setTextColor(locked ? FT_GREEN : FT_YELLOW);
  }
  spr.drawString(buf, 312, 14, uiFont(true));

  // Slot progress: green while a slot is being collected
  spr.fillRect(0, 28, 320, 3, FT_TRACK);
  spr.fillRect(0, 28, msIn * 320 / slotMs, 3, collecting ? FT_GREEN : FT_MUTED);

  // Waterfall, newest row at the bottom
  const int wy = 32;
  xSemaphoreTake(lock, portMAX_DELAY);
  for(int r = 0 ; r < wfCount ; r++)
  {
    const uint8_t *row = wf[(wfHead - 1 - r + WF_H) % WF_H];
    int y = wy + WF_H - 1 - r;
    for(int x = 0 ; x < WF_W ; x++) spr.drawPixel(x, y, wfColour(row[x]));
  }
  // Frequency marks every 500 Hz (WSPR: the 200 Hz band, a mark every 50 Hz)
  if(wspr)
    for(int hz = 1450 ; hz < 1600 ; hz += 50)
      spr.drawFastVLine((hz - 1400) * WF_W / 200, wy, hz == 1500 ? 4 : 2, FT_MUTED);
  else
  for(int hz = 500 ; hz < Ft8Rx::F_MAX ; hz += 500)
    spr.drawFastVLine(hzToX(hz), wy, hz % 1000 ? 2 : 4, FT_MUTED);

  // Messages: dB, audio frequency, text; newest slot first
  const int ly = wy + WF_H + 2, lh = 16, lines = 5;
  const lgfx::IFont *font = uiFont(true);
  int shown = logCount < lines ? logCount : lines;
  for(int i = 0 ; i < shown ; i++)
  {
    const LogEntry &e = logBuf[i];
    int y = ly + i * lh + lh / 2;
    bool fresh = e.slot + 1 >= slotNow;
    bool cq = !strncmp(e.m.text, "CQ ", 3);
    spr.setTextDatum(MR_DATUM);
    spr.setTextColor(fresh ? FT_TEXT : FT_TRACK);
    snprintf(buf, sizeof(buf), "%+d", e.m.snr);
    spr.drawString(buf, 34, y, font);
    snprintf(buf, sizeof(buf), "%u", e.m.freq);
    spr.drawString(buf, 76, y, font);
    spr.setTextDatum(ML_DATUM);
    spr.setTextColor(!fresh ? FT_MUTED : cq ? FT_GREEN : 0xFFFF);
    spr.drawString(e.m.text, 86, y, font);
    if(wspr && fresh) spr.fillCircle((e.m.freq - 1400) * WF_W / 200, wy + 2, 2, FT_GREEN);
    else if(cq && fresh) spr.fillCircle(hzToX(e.m.freq + 22), wy + 2, 2, FT_GREEN);
  }
  int decoded = lastDecoded;
  xSemaphoreGive(lock);

  if(!shown)
  {
    const char *l1, *l2 = nullptr;
    snprintf(buf, sizeof(buf), wspr ? "First window in %d s" : "First slot in %d s", (slotMs - msIn + 999) / 1000);
    if(wspr && !slotUsesClock) { l1 = "WSPR needs the clock"; l2 = "Join Wi-Fi once to set the time, then reopen"; }
    else if(audioInputLevel() < 2) { l1 = "No audio on the decoder input"; l2 = "V4B board needed; unplug headphones"; }
    else if(slotSync.state == Ft8Sync::SEARCH) { l1 = "Finding the slot timing"; l2 = slotUsesClock ? "Lining up with the stations heard" : "No clock: lining up with the stations heard"; }
    else if(wspr && decoded < 0) { l1 = "Listening"; l2 = collecting ? "Decoding after this window (2 min)" : buf; }
    else if(decoded < 0) { l1 = "Listening"; l2 = collecting ? "Decoding at the end of this slot" : buf; }
    else { l1 = "Nothing decoded yet"; l2 = "Check the antenna, or try another band"; }
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(0xFFFF);
    spr.drawString(l1, 160, ly + 26, uiFont(false));
    spr.setTextColor(FT_MUTED);
    if(l2) spr.drawString(l2, 160, ly + 50, font);
  }

  // Footer (R11): a down arrow and the messages decoded, an up arrow and the
  // spots uploaded to PSK Reporter or WSPRnet, both since power on ("-": no
  // upload set)
  spr.drawFastHLine(0, 154, 320, FT_TRACK);
  spr.setTextDatum(BL_DATUM);
  spr.setTextColor(FT_MUTED);
  int fx = 6;
  if(pskPause) { spr.drawString("Sending...", fx, 169, font); fx += spr.textWidth("Sending...", font); }
  else
  {
    char nIn[12], nOut[12];
    snprintf(nIn, sizeof(nIn), "%u", (unsigned)(wspr ? inWspr : inFt8));
    if(wspr ? wsprNetIdx : pskRepIdx) snprintf(nOut, sizeof(nOut), "%u", (unsigned)(wspr ? wsprNetSentTotal() : pskSentTotal()));
    else strcpy(nOut, "-");
    // Down arrow: a stem and a head pointing down
    spr.drawFastVLine(fx + 4, 160, 5, FT_MUTED);
    spr.fillTriangle(fx, 164, fx + 8, 164, fx + 4, 168, FT_MUTED);
    fx += 13;
    spr.drawString(nIn, fx, 169, font);
    fx += spr.textWidth(nIn, font) + 16;
    // Up arrow
    spr.drawFastVLine(fx + 4, 164, 5, FT_MUTED);
    spr.fillTriangle(fx, 164, fx + 8, 164, fx + 4, 160, FT_MUTED);
    fx += 13;
    spr.drawString(nOut, fx, 169, font);
    fx += spr.textWidth(nOut, font);
  }
#ifdef RESONIK_DIAG
  // Test builds: measured sample rate and lost-timing count
  snprintf(buf, sizeof(buf), "  %lu Hz r%lu", (unsigned long)rateNow, (unsigned long)audioTimingRestarts());
  spr.drawString(buf, fx, 169, font);
#endif
  // The station: callsign and locator, as they go to PSK Reporter and WSPRnet
  // (yellow when not set yet). Replaces the "Turn: band  Press: exit" hint, which
  // left no room for them next to the counters.
  {
    const bool haveCall = pskCallValid(pskCallsign), haveLoc = locValid(qthLocator);
    const char *cs = haveCall ? pskCallsign : "no call";
    const char *ls = haveLoc ? qthLocator : "no locator";
    spr.setTextDatum(BR_DATUM);
    spr.setTextColor(haveLoc ? FT_MUTED : FT_YELLOW);
    spr.drawString(ls, 314, 169, font);
    int cx = 314 - spr.textWidth(ls, font) - 10;
    spr.setTextColor(haveCall ? 0xFFFF : FT_YELLOW);
    spr.drawString(cs, cx, 169, font);
  }
  spr.pushSprite(0, 0);
}
