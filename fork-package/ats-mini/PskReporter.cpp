//
// RESONIK R10: PSK Reporter.
//
// The FT8 page (Ft8.cpp) hands every decoded message to pskAddDecode(). The
// sender of each is worked out (PskReporter.h), stations already reported
// within the hour are dropped, and the rest wait in a queue in PSRAM with
// the time their transmission began.
//
// The FT8 page switches Wi-Fi off while it runs (ADC2, which the decoder
// samples, is shared with the Wi-Fi radio), so nothing can be sent while it
// is open, unless Web Control keeps Wi-Fi on. The queue is sent when Wi-Fi is
// back: Network.cpp starts pskSendJob() in the network job task once Wi-Fi is
// connected and the clock is right (in Sync Only mode just before Wi-Fi goes
// off again). Datagrams go out at most once in five minutes, plus a random
// delay, as PSK Reporter asks, unless a datagram is full.
//
// Also here: the Callsign page (Menu -> Ham & SWL -> Callsign), a copy of
// the Locator page's way of typing: turn to change the character in the box,
// click for the next box, a blank box saves, a short press leaves.
//
#include "Common.h"
#include "Themes.h"
#include "Menu.h"
#include "Draw.h"
#include "Utils.h"
#include "Storage.h"
#include "Locator.h"
#include "PskReporter.h"
#include "TcpMode.h"

#include <atomic>
#include <mutex>
#include <time.h>
#include <esp_heap_caps.h>
#include <esp_random.h>
#include <WiFi.h>
#include <WiFiUdp.h>

#ifndef PSK_REPORTER_PORT
#define PSK_REPORTER_PORT  4739      // 14739 is the test listener, see pskreporter.info/pskdev#testing
#endif
#define PSK_REPORTER_HOST  "report.pskreporter.info"

#define PSK_QUEUE        300         // Spots waiting; when full, the oldest go
#define PSK_SEEN         256         // Stations remembered for the hourly repeat check
#define PSK_BATCH        48          // Spots read from the queue at a time
#define PSK_MAX_AGE_S    7200        // Older spots are dropped, not sent
#define PSK_INTERVAL_MS  300000      // Between datagrams: five minutes ...
#define PSK_JITTER_MS    45000       // ... and up to this much more, never in step with the clock
#define PSK_RETRY_MS     120000      // After a failure
#define PSK_LIVE_MS      600000      // Live: between pauses of the decoder (each costs a few slots)
#define PSK_TEMPLATES_MS 3600000     // Record format descriptors: first three datagrams, then hourly

uint8_t pskRepIdx = 0;
const char *const pskRepDesc[3] = { "Off", "At exit", "Live" };
char pskCallsign[PSK_CALL_MAX + 1] = "";

static PskSpot *queue = nullptr;     // Ring: oldest at qHead
static PskSeen *seen = nullptr;
static int qHead = 0;
static std::atomic<int> qCount{0};
static uint32_t qRemoved = 0;        // Spots ever taken off the front, so a send can tell what a drop-oldest did meanwhile
static std::mutex qMutex;

static std::atomic<bool> haveNext{false};
static std::atomic<uint32_t> nextSendMs{0};
static std::atomic<bool> breakActive{false};   // The FT8 page paused decoding for a send
static std::atomic<bool> breakJobDone{false};
static std::atomic<int> lastResult{0};        // >0 spots sent, <0 failed; the main loop reports and clears it

// Network job task only
static volatile uint32_t reportsSent = 0;
static uint32_t datagramsSent = 0;
static uint32_t lastTemplatesMs = 0;
static uint32_t lastIp = 0;
static uint32_t sessionId = 0;
static uint16_t localPort = 0;

bool pskReady()
{
  return(pskRepIdx && pskCallValid(pskCallsign) && locValid(qthLocator));
}

// The page opened: say so when spots cannot be reported
void pskNotice(bool haveClock)
{
  if(!pskRepIdx) return;
  if(!pskCallValid(pskCallsign)) statusShow("PSK Reporter", "Set your callsign first");
  else if(!locValid(qthLocator)) statusShow("PSK Reporter", "Set your locator first");
  else if(!haveClock) statusShow("PSK Reporter", "No clock: not reporting");
}

static bool allocate()
{
  if(queue && seen) return(true);
  void *q = heap_caps_calloc(PSK_QUEUE, sizeof(PskSpot), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  void *s = heap_caps_calloc(PSK_SEEN, sizeof(PskSeen), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if(!q || !s) { heap_caps_free(q); heap_caps_free(s); return(false); }
  queue = (PskSpot *)q;
  seen = (PskSeen *)s;
  return(true);
}

// From the FT8 worker, once for each message of a decoded slot. slotStart is
// the UTC second the transmission began in (not when it was decoded: PSK
// Reporter checks that the time falls in the slot).
void pskAddDecode(const char *text, int snr, uint32_t audioHz, uint32_t dialHz, uint8_t kind, uint8_t channel, uint32_t slotStart)
{
  if(!pskReady() || kind > 1) return;          // FT2 is not a PSK Reporter mode
  PskSpot s;
  memset(&s, 0, sizeof(s));
  if(!pskSender(text, s.call, s.grid)) return;
  s.snr = snr < -128 ? -128 : snr > 127 ? 127 : (int8_t)snr;
  s.kind = kind;
  s.hz = dialHz + audioHz;
  s.t = slotStart;

  std::lock_guard<std::mutex> lock(qMutex);
  if(!allocate()) return;
  if(pskSeenBefore(seen, PSK_SEEN, pskKey(s.call, channel), slotStart)) return;
  int n = qCount.load();
  if(n == PSK_QUEUE) { qHead = (qHead + 1) % PSK_QUEUE; qRemoved++; n--; }      // Full: the oldest goes
  queue[(qHead + n) % PSK_QUEUE] = s;
  qCount.store(n + 1);
}

int pskPending() { return(qCount.load()); }

static bool due()
{
  return(!haveNext.load() || (int32_t)(millis() - nextSendMs.load()) >= 0);
}

static void scheduleNext(uint32_t afterMs)
{
  nextSendMs.store(millis() + afterMs);
  haveNext.store(true);
}

// Live: the FT8 page asks whether it is time to pause. Needs a Wi-Fi mode
// that connects to a network, and Web Control / a TCP program not using the
// radio (those keep Wi-Fi on and the page runs with it).
bool pskLiveWanted(bool haveClock)
{
  return(pskRepIdx == 2 && haveClock && pskReady() && qCount.load() > 0 && due() &&
         wifiModeIdx != NET_OFF && wifiModeIdx != NET_AP_ONLY && !webControlActive() && !tcpClientActive());
}
void pskBreak(bool on) { breakJobDone.store(false); breakActive.store(on); }
bool pskBreakActive() { return(breakActive.load()); }
bool pskBreakDone() { return(breakJobDone.load()); }
void pskBreakFinished() { breakJobDone.store(true); }
void pskBreakFailed() { scheduleNext(PSK_LIVE_MS); }          // No network: not again for ten minutes
uint32_t pskSentTotal() { return(reportsSent); }

// Network.cpp asks, with Wi-Fi up, whether a job should start
bool pskSendWanted()
{
  return(pskReady() && qCount.load() > 0 && due() && clockAvailable());
}

// Copies up to n spots from the front of the queue, and says which spots
// they are (qRemoved at the time)
static int takeBatch(PskSpot *out, int n, uint32_t *firstId)
{
  std::lock_guard<std::mutex> lock(qMutex);
  // Spots too old to be of use go first
  uint32_t now = (uint32_t)time(nullptr);
  while(qCount.load() > 0 && now - queue[qHead].t > PSK_MAX_AGE_S)
  {
    qHead = (qHead + 1) % PSK_QUEUE; qRemoved++; qCount.store(qCount.load() - 1);
  }
  int k = qCount.load() < n ? qCount.load() : n;
  for(int i = 0 ; i < k ; i++) out[i] = queue[(qHead + i) % PSK_QUEUE];
  *firstId = qRemoved;
  return(k);
}

// Takes the sent spots off the queue, unless a full queue already dropped them
static void doneBatch(uint32_t firstId, int used)
{
  std::lock_guard<std::mutex> lock(qMutex);
  int32_t drop = (int32_t)(firstId + used - qRemoved);
  if(drop > qCount.load()) drop = qCount.load();
  if(drop > 0) { qHead = (qHead + drop) % PSK_QUEUE; qRemoved += drop; qCount.store(qCount.load() - drop); }
}

static void softwareName(char *s, size_t n)
{
  snprintf(s, n, "%s ats-mini v%d.%02d-r%d", FIRMWARE_BRAND, VER_APP / 100, VER_APP % 100, VER_RESONIK);
}

// In the network job task (core 0): sends what is waiting, a datagram at a time
static void sendJob()
{
  if(!pskReady() || !clockAvailable() || getWiFiStatus() < 2 || WiFi.status() != WL_CONNECTED) return;

  if(!sessionId)
  {
    sessionId = esp_random();
    localPort = 49152 + esp_random() % 16384;       // The same source port for every datagram
  }

  IPAddress server;
  if(!WiFi.hostByName(PSK_REPORTER_HOST, server))
  {
    lastResult.store(-1);
    scheduleNext(PSK_RETRY_MS);
    return;
  }
  WiFiUDP udp;
  if(!udp.begin(localPort))
  {
    lastResult.store(-1);
    scheduleNext(PSK_RETRY_MS);
    return;
  }

  char software[48];
  softwareName(software, sizeof(software));
  uint8_t buf[PSK_DATAGRAM_MAX];
  PskSpot batch[PSK_BATCH];
  int total = 0;
  bool failed = false;

  for(int round = 0 ; round < 8 ; round++)
  {
    uint32_t firstId;
    int n = takeBatch(batch, PSK_BATCH, &firstId);
    if(!n) break;

    // Descriptors in the first three datagrams, then once an hour, and again
    // when the network address changed (a new connection may be seen by the
    // server as a new sender)
    uint32_t ip = (uint32_t)WiFi.localIP();
    uint32_t nowMs = millis();
    bool templates = datagramsSent < 3 || !lastTemplatesMs || nowMs - lastTemplatesMs >= PSK_TEMPLATES_MS || ip != lastIp;

    size_t used = 0;
    size_t len = pskBuildDatagram(buf, sizeof(buf), (uint32_t)time(nullptr), reportsSent, sessionId,
                                  pskCallsign, qthLocator, software, templates, batch, n, &used);
    if(!len || !used) { failed = true; break; }

    if(!udp.beginPacket(server, PSK_REPORTER_PORT) || udp.write(buf, len) != len || !udp.endPacket())
    {
      failed = true;
      break;
    }
    datagramsSent++;
    reportsSent += used;
    total += used;
    if(templates) { lastTemplatesMs = nowMs ? nowMs : 1; lastIp = ip; }
    doneBatch(firstId, (int)used);
    if(qCount.load() > 0) delay(100);               // A full datagram: the next may follow at once
  }
  udp.stop();

  if(total) lastResult.store(total);
  else if(failed) lastResult.store(-1);
  scheduleNext(failed && !total ? PSK_RETRY_MS : (pskRepIdx == 2 ? PSK_LIVE_MS : PSK_INTERVAL_MS) + esp_random() % PSK_JITTER_MS);
}

void pskSendJob()
{
  sendJob();
  breakJobDone.store(true);            // Whatever came of it, a pause for it can end
}

// Main loop: a line when a send went (or did not)
bool pskTick()
{
  int r = lastResult.exchange(0);
  if(!r) return(false);
  if(currentCmd != CMD_NONE) return(false);          // Not over a page the person is using
  char line[24];
  if(r > 0) snprintf(line, sizeof(line), "%d spot%s sent", r, r == 1 ? "" : "s");
  else snprintf(line, sizeof(line), "Send failed, will retry");
  statusShow("PSK Reporter", line);
  return(true);
}

//
// Callsign page
//
static char edit[PSK_CALL_MAX + 1];
static int pos = 0;

// Characters each box offers; ' ' is "the callsign ends here" (not in the first box)
static const char *boxChars(int i)
{
  return(i ? " ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789/" : "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");
}

void callsignOpen()
{
  memset(edit, ' ', PSK_CALL_MAX);
  edit[PSK_CALL_MAX] = 0;
  if(pskCallsign[0]) memcpy(edit, pskCallsign, strlen(pskCallsign));
  else edit[0] = 'A';                                 // A starting point to turn from
  pos = 0;
  currentCmd = CMD_CALLSIGN;
}

void callsignTurn(int enc)
{
  const char *set = boxChars(pos);
  int n = strlen(set);
  const char *p = strchr(set, edit[pos]);
  int i = p ? p - set : 0;
  i = ((i + enc) % n + n) % n;
  edit[pos] = set[i];
  // A blank ends the callsign: nothing stays after it
  if(edit[pos] == ' ') memset(edit + pos, ' ', PSK_CALL_MAX - pos);
}

static void finish(bool save)
{
  if(save)
  {
    char s[PSK_CALL_MAX + 1];
    memcpy(s, edit, PSK_CALL_MAX); s[PSK_CALL_MAX] = 0;
    char *sp = strchr(s, ' ');
    if(sp) *sp = 0;
    if(!pskCallValid(s))
    {
      statusShow("Callsign", "Not a valid callsign");
      return;                                         // Stay and let the person correct it
    }
    if(strcmp(pskCallsign, s)) { strcpy(pskCallsign, s); prefsRequestSave(SAVE_SETTINGS); }
  }
  currentCmd = CMD_NONE;
}

void callsignClick(bool shortPress)
{
  if(shortPress) { finish(false); return; }
  // Next box; a blank box, or the last one, saves
  if(edit[pos] == ' ' || pos + 1 >= PSK_CALL_MAX) { finish(true); return; }
  pos++;
}

void drawCallsign()
{
  spr.fillSprite(TH.bg);
  spr.fillRoundRect(4, 3, 312, 24, 6, TH.menu_bg);
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(TH.menu_hdr);
  spr.drawString("Callsign", 12, 15, uiFont(false));
  spr.setTextDatum(MR_DATUM);
  spr.drawString(pskCallsign[0] ? pskCallsign : "not set", 308, 15, uiFont(true));

  // Twelve boxes, the one being changed highlighted
  const int bw = 24, gap = 2, x0 = (320 - PSK_CALL_MAX * bw - (PSK_CALL_MAX - 1) * gap) / 2, y0 = 44, bh = 40;
  spr.setTextDatum(MC_DATUM);
  for(int i = 0 ; i < PSK_CALL_MAX ; i++)
  {
    int x = x0 + i * (bw + gap);
    bool sel = i == pos;
    spr.fillRoundRect(x, y0, bw, bh, 4, sel ? TH.menu_hl_bg : TH.menu_bg);
    spr.drawRoundRect(x, y0, bw, bh, 4, sel ? TH.menu_hl_text : TH.menu_border);
    char c[2] = { edit[i] == ' ' ? '-' : edit[i], 0 };
    spr.setTextColor(sel ? TH.menu_hl_text : (edit[i] == ' ' ? TH.text_muted : TH.text));
    spr.drawString(c, x + bw / 2, y0 + bh / 2 + 1, &lgfx::fonts::FreeSansBold12pt7b);
  }

  spr.setTextColor(TH.text_muted);
  spr.drawString("Sent to PSK Reporter as the receiver", 160, 108, uiFont(true));
  spr.drawString(pos ? "Letter, digit, / or - to end" : "Letter or digit", 160, 128, uiFont(true));

  spr.setTextDatum(BC_DATUM);
  spr.drawString("Turn: change  Click: next/save  Press: cancel", 160, 169, uiFont(true));
}
