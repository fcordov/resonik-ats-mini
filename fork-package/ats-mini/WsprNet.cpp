//
// RESONIK R11: WSPR spots to wsprnet.org. The WSPR page hands every decoded
// message over (wsprNetAdd), they wait in a queue in PSRAM and are posted
// one by one, as WSJT-X does, when Wi-Fi is up: Network.cpp starts
// wsprNetSendJob() in the network job task. Like the FT8 page the WSPR page
// has Wi-Fi off while it decodes; "Live" makes it skip one window in five
// (when spots are waiting) to bring Wi-Fi up for a send, see Ft8.cpp.
//
#include "Common.h"
#include "Utils.h"
#include "Menu.h"
#include "Storage.h"
#include "Locator.h"
#include "PskReporter.h"
#include "TcpMode.h"
#include "WsprNet.h"
#include "Wspr.h"

#include <atomic>
#include <mutex>
#include <time.h>
#include <esp_heap_caps.h>
#include <WiFi.h>

#define WSPRNET_HOST     "wsprnet.org"
#define WSPRNET_PATH     "/post/"
#define WSN_QUEUE        300          // Spots waiting; when full, the oldest go
#define WSN_MAX_AGE_S    10800        // Older spots are dropped
#define WSN_RETRY_MS     120000       // After a failure
#define WSN_JOB_MAX_MS   100000       // A send job does not hold Wi-Fi longer than this

uint8_t wsprNetIdx = 0;
const char *const wsprNetDesc[3] = { "Off", "At exit", "Live" };

static WsprSpot *queue = nullptr;     // Ring: oldest at qHead
static int qHead = 0;
static std::atomic<int> qCount{0};
static uint32_t qRemoved = 0;
static std::mutex qMutex;

static std::atomic<bool> haveRetry{false};
static std::atomic<uint32_t> retryAtMs{0};
static std::atomic<int> lastResult{0};
static volatile uint32_t sentTotal = 0;

bool wsprNetReady()
{
  return(wsprNetIdx && pskCallValid(pskCallsign) && locValid(qthLocator));
}

// The receiver's dial frequency of each spot (the form's rqrg), kept beside
// the queue
static uint32_t *dials = nullptr;

void wsprNetAdd(const char *call, const char *grid, int dbm, int drift, int snr, float dt, float audioHz,
                uint32_t windowStart, uint32_t dialHz)
{
  if(!wsprNetReady()) return;
  std::lock_guard<std::mutex> lock(qMutex);
  if(!queue)
  {
    queue = (WsprSpot *)heap_caps_calloc(WSN_QUEUE, sizeof(WsprSpot), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    dials = (uint32_t *)heap_caps_calloc(WSN_QUEUE, sizeof(uint32_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if(!queue || !dials) { heap_caps_free(queue); heap_caps_free(dials); queue = nullptr; dials = nullptr; return; }
  }
  WsprSpot s;
  memset(&s, 0, sizeof(s));
  strncpy(s.call, call, sizeof(s.call) - 1);
  strncpy(s.grid, grid, sizeof(s.grid) - 1);
  s.dbm = (int8_t)dbm;
  s.drift = (int8_t)drift;
  s.snr = (int16_t)snr;
  s.dt = (int16_t)lroundf(dt * 10.0f);
  s.hz = dialHz + (uint32_t)lroundf(audioHz);
  s.t = windowStart;
  int n = qCount.load();
  if(n == WSN_QUEUE) { qHead = (qHead + 1) % WSN_QUEUE; qRemoved++; n--; }
  int at = (qHead + n) % WSN_QUEUE;
  queue[at] = s;
  dials[at] = dialHz;
  qCount.store(n + 1);
}

int wsprNetPending() { return(qCount.load()); }
uint32_t wsprNetSentTotal() { return(sentTotal); }

static bool retryOk()
{
  return(!haveRetry.load() || (int32_t)(millis() - retryAtMs.load()) >= 0);
}

bool wsprNetSendWanted()
{
  return(wsprNetReady() && qCount.load() > 0 && retryOk() && clockAvailable());
}

// Live: is it worth skipping a window for a send?
bool wsprNetBreakWanted()
{
  return(wsprNetIdx == 2 && wsprNetReady() && qCount.load() > 0 && retryOk() && clockAvailable() &&
         wifiModeIdx != NET_OFF && wifiModeIdx != NET_AP_ONLY && !webControlActive() && !tcpClientActive());
}

void wsprNetBreakFailed()
{
  retryAtMs.store(millis() + 10 * WSN_RETRY_MS);      // Twenty minutes
  haveRetry.store(true);
}

// One spot: false if it did not go
static bool postSpot(const WsprSpot &s, uint32_t dialHz)
{
  char body[400], head[200];
  char version[24];
  snprintf(version, sizeof(version), "%s-%d.%02d-r%d", FIRMWARE_BRAND, VER_APP / 100, VER_APP % 100, VER_RESONIK);
  size_t n = wsprNetBody(body, sizeof(body), s, pskCallsign, qthLocator, dialHz, version);
  if(!n) return(true);                                // Cannot be built: drop it rather than get stuck
  WiFiClient client;
  client.setTimeout(6);
  if(!client.connect(WSPRNET_HOST, 80, 6000)) return(false);
  int hl = snprintf(head, sizeof(head),
    "POST " WSPRNET_PATH " HTTP/1.1\r\nHost: " WSPRNET_HOST "\r\nUser-Agent: %s\r\nContent-Type: application/x-www-form-urlencoded\r\nContent-Length: %u\r\nConnection: close\r\n\r\n",
    version, (unsigned)n);
  client.write((const uint8_t *)head, hl);
  client.write((const uint8_t *)body, n);
  // The status line
  uint32_t t0 = millis();
  String line;
  while(client.connected() && millis() - t0 < 6000)
  {
    if(client.available()) { line = client.readStringUntil('\n'); break; }
    delay(10);
  }
  if(!line.length() && client.available()) line = client.readStringUntil('\n');
  client.stop();
  return(line.startsWith("HTTP/1.") && line.indexOf(" 200") > 0);
}

// In the network job task (core 0)
void wsprNetSendJob()
{
  // Spots of the window that was decoded last may not be in the queue yet
  for(int i = 0 ; i < 140 && wsprBusy() ; i++) delay(500);

  if(wsprNetReady() && clockAvailable() && getWiFiStatus() >= 2 && WiFi.status() == WL_CONNECTED)
  {
    uint32_t start = millis();
    int sent = 0, fails = 0;
    while(millis() - start < WSN_JOB_MAX_MS)
    {
      WsprSpot s;
      uint32_t dial, firstId;
      {
        std::lock_guard<std::mutex> lock(qMutex);
        uint32_t now = (uint32_t)time(nullptr);
        while(qCount.load() > 0 && now - queue[qHead].t > WSN_MAX_AGE_S)
        {
          qHead = (qHead + 1) % WSN_QUEUE; qRemoved++; qCount.store(qCount.load() - 1);
        }
        if(qCount.load() == 0) break;
        s = queue[qHead];
        dial = dials[qHead];
        firstId = qRemoved;
      }
      if(postSpot(s, dial))
      {
        std::lock_guard<std::mutex> lock(qMutex);
        if(qRemoved == firstId && qCount.load() > 0) { qHead = (qHead + 1) % WSN_QUEUE; qRemoved++; qCount.store(qCount.load() - 1); }
        sent++;
        fails = 0;
      }
      else if(++fails >= 3) break;
      delay(200);                                      // As WSJT-X does between spots
    }
    sentTotal = sentTotal + sent;
    if(sent) lastResult.store(sent);
    else if(fails) lastResult.store(-1);
    if(fails) { retryAtMs.store(millis() + WSN_RETRY_MS); haveRetry.store(true); }
  }
  pskBreakFinished();                                  // A pause made for this send can end
}

bool wsprNetTick()
{
  int r = lastResult.exchange(0);
  if(!r) return(false);
  if(currentCmd != CMD_NONE) return(false);
  char line[28];
  if(r > 0) snprintf(line, sizeof(line), "%d spot%s sent", r, r == 1 ? "" : "s");
  else snprintf(line, sizeof(line), "Send failed, will retry");
  statusShow("WSPRnet", line);
  return(true);
}
