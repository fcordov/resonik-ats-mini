#include "Common.h"
#include "Diag.h"
#include "Storage.h"
#include "Utils.h"
#include "Menu.h"
#include "TcpMode.h"
#include "Web.h"
#include "WifiSetup.h"

#include <atomic>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <sys/time.h>
#include <esp_sntp.h>
#include <esp_wifi.h>
#include <ESPmDNS.h>
#include <HTTPClient.h>
#include "HttpDate.h"
#include "Resonik.h"
#include "Ota.h"
#include "UpdateNotice.h"
#include "CwAudio.h"
#include "PskReporter.h"
#include "WsprNet.h"

#define CONNECT_TIME  3000  // Time of inactivity to start connecting WiFi
#define WIFI_TOTAL_TIMEOUT  30000
#define WIFI_ATTEMPT_TIMEOUT  5000
#define WIFI_DISCOVERY_TIMEOUT  15000 // Leave time to connect after probing hidden APs
#define NTP_TIMEOUT  45000 // Allow startup delay and fallback to the third server
#define HTTP_TIME_AFTER 12000 // No NTP reply by then: read the time from a web server instead
#define HTTP_TIME_TRIES 3     // Web attempts at 12, 22 and 32 s, all before NTP_TIMEOUT

const int8_t wifiPowerOptions[] = {
  2, 5, 7, 9, 11, 13, 14, 15, 17, 18, 20
};
const size_t wifiPowerCount = sizeof(wifiPowerOptions) / sizeof(wifiPowerOptions[0]);

std::atomic<int8_t> wifiPowerDbm{WIFI_POWER_DEFAULT_DBM};

bool wifiPowerValid(int power)
{
  for(int8_t option : wifiPowerOptions)
    if(power == option) return true;
  return false;
}

// RESONIK R5: the radio's Wi-Fi Power (R3: Normal, Low, Lowest) and the
// original's Config page setting (v2.47) are one setting in dBm, the same list
// on the radio's Wi-Fi page and menu, in Web Control and on the Config page.
// Lower power helps boards that reset when Wi-Fi transmits; 17 dBm as before.
const char *const wifiPowerDesc[] = {
  "2 dBm", "5 dBm", "7 dBm", "9 dBm", "11 dBm", "13 dBm", "14 dBm", "15 dBm", "17 dBm", "18 dBm", "20 dBm"
};
static_assert(sizeof(wifiPowerDesc) / sizeof(wifiPowerDesc[0]) == sizeof(wifiPowerOptions) / sizeof(wifiPowerOptions[0]),
              "one label per Wi-Fi power");

int wifiPowerIndex()
{
  int8_t power = wifiPowerDbm.load();
  int fallback = 0;
  for(size_t i = 0; i < wifiPowerCount; i++)
  {
    if(wifiPowerOptions[i] == power) return(i);
    if(wifiPowerOptions[i] == WIFI_POWER_DEFAULT_DBM) fallback = i;
  }
  return(fallback);
}

void wifiSetPowerIndex(int index)
{
  if(index < 0 || index >= (int)wifiPowerCount) return;
  wifiPowerDbm = wifiPowerOptions[index];
  wifiApplyPower();
}

bool wifiApplyPower()
{
  // Keep the setting for the next startup when Wi-Fi is off.
  if(WiFi.getMode() == WIFI_MODE_NULL) return true;
  // Integer labels 9 and 17 represent SDK limits of 8.5 and 16.5 dBm.
  int8_t powerDbm = wifiPowerDbm.load();
  int8_t powerQuarterDbm = powerDbm * 4;
  if(powerDbm == 9 || powerDbm == 17) powerQuarterDbm -= 2;
  return esp_wifi_set_max_tx_power(powerQuarterDbm) == ESP_OK;
}

String receiverName;

String receiverHostname(String name)
{
  name.toLowerCase();
  name.replace(' ', '-');
  return name;
}

bool receiverNameValid(const String &name)
{
  if(name.length() > RECEIVER_NAME_MAX) return false;
  for(size_t i = 0; i < name.length(); ++i)
  {
    char c = name[i];
    if((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) continue;
    if((c != '-' && c != ' ') || i == 0 || i + 1 == name.length()) return false;
  }
  return true;
}

enum class NetState : uint8_t { Idle, Scanning, Probing, Connecting, Retry, Online };
static NetState netState = NetState::Idle;
static uint8_t activeNetMode = NET_OFF;
// R9: what the scans of this connection found (for the failure message)
static uint8_t scanFails = 0;   // Failed scans (kept for diagnostics)
static bool scanOk = false, savedSeen = false;
static uint32_t netStarted, attemptStarted;
static std::atomic<bool> connectRequested{false};
static std::atomic<bool> timeSynchronized{false};
static std::atomic<bool> quickTimeDone{false};    // R6: set by the quick NTP check
static std::atomic<uint32_t> lastTimeSyncMs{0};   // R6: millis() of the last good sync
static std::atomic<int32_t> lastQuickFixMs{0};    // R6: how far the clock was moved, ms
// Retain NTP precedence over RDS even if the user resets clock validity.
static bool ntpHasTime = false;
// HTTP Date fallback attempts on this connection, for networks that block or delay NTP.
static uint8_t httpTimeTried = 0;
static bool httpTimeSync(uint32_t *epoch);
static char timeSyncDiag[48] = "";

//
// RESONIK: web requests (time from a web server, propagation data) run in a
// background task. They can take many seconds when the network is slow or
// blocks them, and in the main loop that froze the knob, the menu and the
// screen (test build 9b log: 8 s, 24 s and 36 s stalls after reconnects).
//
#define NET_JOB_TIME 1
#define NET_JOB_PROP 2
#define NET_JOB_REL  4   // RESONIK R5: new version notice
#define NET_JOB_NTP  8   // RESONIK R6: quick time check for the decoder pages
#define NET_JOB_PSK  16  // RESONIK R10: spots for PSK Reporter
#define NET_JOB_WSPR 32  // RESONIK R11: spots for wsprnet.org
static TaskHandle_t netJobTask = nullptr;
static std::atomic<uint8_t> netJobs{0};
static std::atomic<bool> netJobBusy{false};
static void netJobStart(uint8_t jobs);
static std::atomic<int8_t> httpTimeResult{-1};   // -1 none yet, 0 failed, 1 epoch ready
static std::atomic<uint32_t> httpTimeEpoch{0};
static std::atomic<uint32_t> httpTimeAtMs{0};    // R6: millis() when the reply came

//
// RESONIK R6: one NTP exchange with a round-trip correction, for the decoder
// pages. FT8 and FT4 need the clock within about a second; SNTP refreshes it
// only every four hours, and the pages switch Wi-Fi off while they run, so
// each page asks for a fresh check (at most every ten minutes) before that.
//
static bool ntpQuery(const char *host, int64_t *offsetUs)
{
  WiFiUDP udp;
  IPAddress ip;
  if(!WiFi.hostByName(host, ip)) return(false);
  if(!udp.begin(0)) return(false);
  uint8_t pkt[48] = { 0x23 };              // LI 0, version 4, client
  struct timeval t1, t4;
  gettimeofday(&t1, nullptr);
  bool ok = false;
  if(udp.beginPacket(ip, 123) && udp.write(pkt, sizeof(pkt)) == sizeof(pkt) && udp.endPacket())
  {
    uint32_t start = millis();
    while(millis() - start < 1500)
    {
      if(udp.parsePacket() >= 48)
      {
        gettimeofday(&t4, nullptr);
        udp.read(pkt, sizeof(pkt));
        if((pkt[1] == 0) || (pkt[1] > 15)) break;    // Kiss-o'-death or bad stratum
        auto ts = [&](int o) -> int64_t {
          uint32_t sec = ((uint32_t)pkt[o] << 24) | ((uint32_t)pkt[o+1] << 16) | ((uint32_t)pkt[o+2] << 8) | pkt[o+3];
          uint32_t frac = ((uint32_t)pkt[o+4] << 24) | ((uint32_t)pkt[o+5] << 16) | ((uint32_t)pkt[o+6] << 8) | pkt[o+7];
          return((int64_t)(sec - 2208988800UL) * 1000000 + (((uint64_t)frac * 1000000) >> 32));
        };
        int64_t T1 = (int64_t)t1.tv_sec * 1000000 + t1.tv_usec;
        int64_t T4 = (int64_t)t4.tv_sec * 1000000 + t4.tv_usec;
        int64_t T2 = ts(32), T3 = ts(40);
        if(T2 > 1700000000LL * 1000000 && T4 - T1 < 1000000)
        {
          *offsetUs = ((T2 - T1) + (T3 - T4)) / 2;
          ok = true;
        }
        break;
      }
      delay(10);
    }
  }
  udp.stop();
  return(ok);
}

static void quickNtpSync()
{
  if(getWiFiStatus() < 2) return;
  static const char *const hosts[] = { "atsmini.pool.ntp.org", "time.cloudflare.com" };
  for(const char *h : hosts)
  {
    int64_t off;
    if(!ntpQuery(h, &off)) continue;
    // Small differences stay: a step backwards would upset the slot timing
    if(off > 50000 || off < -50000)
    {
      struct timeval tv;
      gettimeofday(&tv, nullptr);
      int64_t us = (int64_t)tv.tv_sec * 1000000 + tv.tv_usec + off;
      tv.tv_sec = (time_t)(us / 1000000);
      tv.tv_usec = (suseconds_t)(us % 1000000);
      settimeofday(&tv, nullptr);
    }
    lastQuickFixMs = (int32_t)(off / 1000);
    lastTimeSyncMs = millis();
    quickTimeDone = true;
    return;
  }
}

// Decoder pages call this as they open. True if a check was started (the
// page then waits for netJobsBusy() to clear before switching Wi-Fi off).
bool netQuickTimeCheck()
{
  if(getWiFiStatus() < 2) return(false);
  uint32_t last = lastTimeSyncMs;
  if(last && millis() - last < 10UL * 60UL * 1000UL) return(false);
  netJobStart(NET_JOB_NTP);
  return(true);
}

// Age of the last good time sync in seconds (UINT32_MAX: never), and the last
// correction, for the decoder pages
uint32_t netTimeSyncAge()
{
  uint32_t last = lastTimeSyncMs;
  return(last ? (millis() - last) / 1000 : UINT32_MAX);
}
int32_t netLastClockFixMs() { return(lastQuickFixMs); }


static void netJobWork(void *)
{
  for(;;)
  {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    for(;;)
    {
      // Busy first, then take the jobs: netStop() sees one or the other
      netJobBusy = true;
      uint8_t jobs = netJobs.exchange(0);
      if(!jobs) { netJobBusy = false; break; }
      diagStep(40);
      if(jobs & NET_JOB_TIME)
      {
        uint32_t epoch = 0;
        bool ok = getWiFiStatus() >= 2 && httpTimeSync(&epoch);
        httpTimeEpoch = epoch;
        httpTimeAtMs = millis();
        httpTimeResult = ok ? 1 : 0;
      }
      if(jobs & NET_JOB_NTP) quickNtpSync();
      if(jobs & NET_JOB_PSK) pskSendJob();
      if(jobs & NET_JOB_WSPR) wsprNetSendJob();
      if(jobs & NET_JOB_PROP) propagationFetch();
      if(jobs & NET_JOB_REL)
      {
        uint32_t version = 0;
        bool ok = getWiFiStatus() >= 2 && otaFetchLatestVersion(&version);
        updNoticeChecked(ok, version);
      }
      diagStep(41);
      netJobBusy = false;
    }
  }
}

// A web request is running or waiting. Wi-Fi must not be switched off under
// it: that crashes the network stack (test build 11 rebooted on the FT8 page).
bool netJobsBusy() { return(netJobBusy || netJobs != 0); }


// RESONIK R6: the propagation page asks for data in the background
void netRequestPropagation()
{
  if(getWiFiStatus() >= 2) netJobStart(NET_JOB_PROP);
  else propagationFetch();   // Only records "no Wi-Fi"; returns at once
}

static void netJobStart(uint8_t jobs)
{
  // Core 0, beside the Wi-Fi stack; TLS needs the large stack
  if(!netJobTask && xTaskCreatePinnedToCore(netJobWork, "netjob", 12288, nullptr, 1, &netJobTask, 0) != pdPASS)
  {
    netJobTask = nullptr;
    return;
  }
  netJobs |= jobs;
  xTaskNotifyGive(netJobTask);
}

// Keep the strongest identified AP for each of the three saved networks.
struct WiFiNetwork
{
  String ssid, password;
  int32_t rssi;
  int32_t channel;
  uint8_t bssid[6];
  bool tried;
  bool open;
};
static WiFiNetwork wifiNetworks[3];
// Scan results stay alive while hidden APs are identified using saved credentials.
static int probeAP = 0;
static uint8_t probeNetwork = 0;

//
// Access Point (AP) mode settings
//
static const char *apPWD     = 0;       // No password
static const int   apChannel = 10;      // WiFi channel number (1..13)
static const bool  apHideMe  = false;   // TRUE: disable SSID broadcast
static const int   apClients = 3;       // Maximum simultaneous connected clients

static bool itIsTimeToWiFi = false; // TRUE: Need to connect to WiFi
static uint32_t connectTime = 0;

static bool wifiScanHidden = false;

static void wifiInitAP();
static void wifiStartScan();
static void wifiTryNext();
static void wifiProbeNext();
static void wifiRememberAP(WiFiNetwork &network, int index);
static void wifiConnected(uint32_t now);
static void wifiConnectionFailed();
static void wifiRegisterPowerLevelCallback();
static void wifiPowerLevelOnEvent(WiFiEvent_t event);

//
// Delayed WiFi connection
//
void netSetScanHidden(bool enabled)
{
  wifiScanHidden = enabled;
}

void netRequestConnect()
{
  // The web callback runs on another task. The main loop owns the deadline.
  connectRequested.store(true);
}

// RESONIK R10: Sync Only switches Wi-Fi off as soon as the clock is set. Spots
// waiting for PSK Reporter are sent first (the job is short; netStop() would
// also wait for it), then the same message as before is shown.
static const char *syncStopMsg = nullptr;
static uint32_t syncStopAt = 0;

static void syncFinished(const char *msg)
{
  uint8_t jobs = 0;
  if(pskSendWanted()) jobs |= NET_JOB_PSK;
  if(wsprNetSendWanted()) jobs |= NET_JOB_WSPR;
  if(jobs && !netJobsBusy())
  {
    syncStopMsg = msg;
    syncStopAt = millis();
    netJobStart(jobs);
    return;
  }
  netStop();
  statusShow(msg);
}

bool netTickTime()
{
  bool changed = false;
  uint32_t now = millis();

  if(connectRequested.exchange(false))
  {
    connectTime = now;
    itIsTimeToWiFi = true;
  }
  if(itIsTimeToWiFi && now - connectTime > CONNECT_TIME)
  {
    netInit(wifiModeIdx);
    now = millis();
  }

  if(quickTimeDone.exchange(false))
  {
    // R6: the quick check set (or confirmed) the time; no other jobs follow it
    ntpHasTime = true;
    clockTimeSynchronized();
    changed = true;
  }

  if(timeSynchronized.exchange(false))
  {
    // SNTP has already set system time. Only the main task touches receiver state.
    ntpHasTime = true;
    lastTimeSyncMs = millis();
    clockTimeSynchronized();
    changed = true;
    // RESONIK: while online, also fetch propagation data (in the background;
    // not in Sync mode, which switches Wi-Fi off right away)
    if(netState == NetState::Online && activeNetMode != NET_SYNC) netJobStart(NET_JOB_PROP);
    if(netState == NetState::Online && activeNetMode == NET_SYNC) syncFinished("Time synchronized");
  }

  // Accept a completed connection before checking its overall timeout.
  // Probe associations are handled separately and do not start network services.
  if(netState == NetState::Scanning || netState == NetState::Connecting || netState == NetState::Retry)
  {
    if(WiFi.status() == WL_CONNECTED)
    {
      wifiConnected(now);
      return true;
    }
    if(now - netStarted >= WIFI_TOTAL_TIMEOUT)
    {
      wifiConnectionFailed();
      return changed;
    }
  }

  switch(netState)
  {
    case NetState::Idle:
      break;

    case NetState::Scanning:
    {
      int count = WiFi.scanComplete();
      if(count != WIFI_SCAN_RUNNING)
      {
        // R9: remember what the scans found, to say why a connection failed
        if(count < 0) ++scanFails; else scanOk = true;
        for(auto &network : wifiNetworks)
        {
          network.rssi = INT32_MIN;
          network.channel = 0;
          network.tried = false;
          network.open = false;
          for(int i = 0; i < count; ++i)
            if(network.ssid.length() && WiFi.SSID(i) == network.ssid && WiFi.RSSI(i) > network.rssi)
            {
              wifiRememberAP(network, i);
              savedSeen = true;
            }
        }
        probeAP = probeNetwork = 0;
        wifiProbeNext();
      }
      break;
    }

    case NetState::Probing:
    {
      // Association is enough to identify an AP; do not wait for DHCP during probes.
      bool connected = WiFi.STA.connected();
      bool discoveryExpired = now - netStarted >= WIFI_DISCOVERY_TIMEOUT;
      if(connected || discoveryExpired || now - attemptStarted >= WIFI_ATTEMPT_TIMEOUT)
      {
        if(connected)
        {
          wifiRememberAP(wifiNetworks[probeNetwork], probeAP);
          ++probeAP;
          probeNetwork = 0;
        }
        else
          ++probeNetwork;
        WiFi.disconnect();
        wifiProbeNext();
      }
      break;
    }

    case NetState::Connecting:
      if(now - attemptStarted >= WIFI_ATTEMPT_TIMEOUT)
      {
        WiFi.disconnect();
        wifiTryNext();
      }
      break;

    case NetState::Retry:
      if(now - attemptStarted >= 1000) wifiStartScan();
      break;

    case NetState::Online:
    {
      // R10: Sync Only was waiting for the PSK Reporter send
      if(syncStopMsg && (!netJobsBusy() || now - syncStopAt >= 110000))
      {
        const char *msg = syncStopMsg;
        netStop();                       // Also clears syncStopMsg
        statusShow(msg);
        break;
      }
      // Result of a web time request made in the background
      int8_t result = httpTimeResult.exchange(-1);
      // R6: the Date header is cut to whole seconds, so on average the time
      // is half a second later; and the main loop may take it up a while after
      // R9: an answer is a success even when the clock was already right
      // (clockSetEpochMs() returns false then; that ended in "Time sync failed")
      if(result == 1)
      {
        clockSetEpochMs((uint64_t)httpTimeEpoch.load() * 1000 + 500 + (millis() - httpTimeAtMs.load()));
        httpTimeTried = HTTP_TIME_TRIES;   // Done for this connection
        changed = true;
        if(activeNetMode != NET_SYNC) netJobStart(NET_JOB_PROP);
        if(activeNetMode == NET_SYNC) syncFinished("Time set from web");
        break;
      }
      // Retry: right after joining Wi-Fi, DNS and routing are sometimes not ready yet.
      // Not again on every reconnect (FT8 and CW pages pause Wi-Fi) once the clock
      // is set, unless the user asked for a time sync.
      if(!ntpHasTime && httpTimeTried < HTTP_TIME_TRIES && !netJobBusy &&
         (activeNetMode == NET_SYNC || !clockAvailable()) &&
         now - attemptStarted >= HTTP_TIME_AFTER + httpTimeTried * 10000u)
      {
        httpTimeTried++;
        netJobStart(NET_JOB_TIME);
      }
      // RESONIK R5: new version notice, in the background. Not while the
      // audio is being sampled (a decoder page, the CW strip, Listen in the
      // browser): it waits until that ends. See the sampler in CwAudio.cpp.
      if(activeNetMode != NET_SYNC && !netJobBusy && clockAvailable() &&
         !audioSampling() && updNoticeDue(now))
        netJobStart(NET_JOB_REL);
      // R10: PSK Reporter spots, in the background. Not while the audio is
      // being sampled (Web Control kept Wi-Fi on under a decoder page): as
      // for the new version notice, it waits until that ends.
      if(activeNetMode != NET_SYNC && !netJobBusy && !audioSampling())
      {
        if(pskSendWanted()) netJobStart(NET_JOB_PSK);
        else if(wsprNetSendWanted()) netJobStart(NET_JOB_WSPR);     // R11
      }
      if(activeNetMode == NET_SYNC && !syncStopMsg && now - attemptStarted >= NTP_TIMEOUT)
      {
        netStop();
        statusShow("Time sync failed", timeSyncDiag[0] ? timeSyncDiag : nullptr, 20000);
      }
      break;
    }
  }
  return changed;
}

//
// Get current connection status
// (-1 - not connected, 0 - disabled, 1 - connected, 2 - connected to network)
//
int8_t getWiFiStatus()
{
  wifi_mode_t mode = WiFi.getMode();

  switch(mode)
  {
    case WIFI_MODE_NULL:
      return(0);
    case WIFI_AP:
      return(WiFi.softAPgetStationNum()? 1 : -1);
    case WIFI_STA:
      return(WiFi.status()==WL_CONNECTED? 2 : -1);
    case WIFI_AP_STA:
      return((WiFi.status()==WL_CONNECTED)? 2 : WiFi.softAPgetStationNum()? 1 : -1);
    default:
      return(-1);
  }
}

char *getWiFiIPAddress()
{
  static char ip[16];
  return strcpy(ip, WiFi.status()==WL_CONNECTED ? WiFi.localIP().toString().c_str() : "");
}

//
// Stop WiFi hardware
//
void netStop()
{
  // Let a running web request finish first (its own timeouts end it); one
  // still waiting is dropped. Pages that pause Wi-Fi wait for netJobsBusy()
  // to clear instead, so this only waits when the user switches Wi-Fi off.
  netJobs = 0;
  syncStopMsg = nullptr;
  for(uint32_t t = millis(); netJobBusy && millis() - t < 15000; ) delay(20);

  // Online owns the SNTP client, including while waiting for the first reply.
  if(netState == NetState::Online) esp_sntp_stop();
  netState = NetState::Idle;
  itIsTimeToWiFi = false;
  connectRequested.store(false);
  timeSynchronized.store(false);
  WiFi.setAutoReconnect(false);
  esp_wifi_scan_stop();
  tcpStop();
  MDNS.end();
  // R9: a mode change in the menu switched Wi-Fi off and straight on again,
  // and the scan that followed often failed (no connection until a reboot).
  // Close the access point and its clients first, and give the driver time
  // to stop completely before anything starts it again.
  wifi_mode_t was = WiFi.getMode();
  if(was & WIFI_AP) WiFi.softAPdisconnect(true);
  if(was & WIFI_STA) WiFi.disconnect(false, false);
  // Disabling WiFi stops both interfaces and any pending connection.
  WiFi.mode(WIFI_MODE_NULL);
  WiFi.scanDelete();
  if(was != WIFI_MODE_NULL) delay(300);
  statusShow(nullptr);
}

//
// Initialize WiFi network and services
//
void netInit(uint8_t netMode)
{
  // Always disable WiFi first
  netStop();
  wifiRegisterPowerLevelCallback();

  if(netMode == NET_OFF) return;
  wifi_mode_t mode = WIFI_STA;
  if(netMode == NET_AP_ONLY) mode = WIFI_AP;
  else if(netMode == NET_AP_CONNECT) mode = WIFI_AP_STA;
  WiFi.mode(mode);
  // R9: the first scan needs the station interface up (as at power-on)
  if(mode & WIFI_STA)
    for(uint32_t t = millis(); !WiFi.STA.started() && millis() - t < 1500; ) delay(20);
  if(netMode == NET_AP_ONLY || netMode == NET_AP_CONNECT) wifiInitAP();

  activeNetMode = netMode;
  scanFails = 0;
  scanOk = savedSeen = false;

  // Load saved station credentials and scan preferences.
  prefs.begin("network", true, STORAGE_PARTITION);
  wifiScanHidden = prefs.getBool("wifiscanhidden", false);
  for(int i = 0; i < 3; ++i)
  {
    char key[16];
    snprintf(key, sizeof(key), "wifissid%d", i + 1);
    wifiNetworks[i].ssid = prefs.getString(key, "");
    snprintf(key, sizeof(key), "wifipass%d", i + 1);
    wifiNetworks[i].password = prefs.getString(key, "");
  }
  prefs.end();

  if(netMode != NET_SYNC)
  {
    webInit();
    MDNS.begin(receiverHostname(receiverName));
    MDNS.addService("http", "tcp", 80);
  }

  if(netMode > NET_AP_ONLY)
  {
    if(!wifiNetworks[0].ssid.length() && !wifiNetworks[1].ssid.length() && !wifiNetworks[2].ssid.length())
    {
      wifiConnectionFailed();
      return;
    }
    netStarted = millis();
    statusShow("Connecting to WiFi network...", nullptr, 0);
    wifiStartScan();
  }
  else
  {
    statusShow(("Use Access Point " + receiverName).c_str(), ("IP : 10.1.1.1 or " + receiverHostname(receiverName) + ".local").c_str());
    wifiPopupShowAp();
  }
}

bool ntpIsAvailable()
{
  return ntpHasTime;
}

static void wifiRegisterPowerLevelCallback()
{
  static bool registered = false;

  if(registered) return;

  WiFi.onEvent(wifiPowerLevelOnEvent, ARDUINO_EVENT_WIFI_AP_START);
  WiFi.onEvent(wifiPowerLevelOnEvent, ARDUINO_EVENT_WIFI_STA_START);
  registered = true;
}

static void wifiPowerLevelOnEvent(WiFiEvent_t event)
{
  (void)event;
  wifiApplyPower();
}

//
// Initialize WiFi access point (AP)
//
static void wifiInitAP()
{
  // These are our own access point (AP) addresses
  IPAddress ip(10, 1, 1, 1);
  IPAddress gateway(10, 1, 1, 1);
  IPAddress subnet(255, 255, 255, 0);

  // Start as access point (AP)
  WiFi.softAP(receiverName.c_str(), apPWD, apChannel, apHideMe, apClients);
  WiFi.softAPConfig(ip, gateway, subnet);
}

//
// Connect to a WiFi network
//
static void wifiStartScan()
{
  netState = NetState::Scanning;
  WiFi.scanNetworks(true, wifiScanHidden);
}

static void wifiRememberAP(WiFiNetwork &network, int index)
{
  network.rssi = WiFi.RSSI(index);
  network.channel = WiFi.channel(index);
  network.open = WiFi.encryptionType(index) == WIFI_AUTH_OPEN;
  memcpy(network.bssid, WiFi.BSSID(index), sizeof(network.bssid));
}

static void wifiProbeNext()
{
  int count = WiFi.scanComplete();
  while(wifiScanHidden && probeAP < count && millis() - netStarted < WIFI_DISCOVERY_TIMEOUT)
  {
    if(!WiFi.SSID(probeAP).length())
    {
      while(probeNetwork < ITEM_COUNT(wifiNetworks))
      {
        auto &network = wifiNetworks[probeNetwork];
        if(!network.ssid.length() || WiFi.RSSI(probeAP) <= network.rssi)
        {
          ++probeNetwork;
          continue;
        }
        // A successful association identifies this anonymous BSSID before ranking it.
        netState = NetState::Probing;
        attemptStarted = millis();
        const char *password = WiFi.encryptionType(probeAP) == WIFI_AUTH_OPEN || !network.password.length() ?
          nullptr : network.password.c_str();
        WiFi.begin(network.ssid.c_str(), password, WiFi.channel(probeAP), WiFi.BSSID(probeAP));
        return;
      }
    }
    ++probeAP;
    probeNetwork = 0;
  }
  WiFi.scanDelete();
  wifiTryNext();
}

static void wifiTryNext()
{
  WiFiNetwork *best = nullptr;
  for(auto &network : wifiNetworks)
    if(network.ssid.length() && !network.tried && network.channel &&
       (!best || network.rssi > best->rssi))
      best = &network;

  if(!best)
  {
    netState = NetState::Retry;
    attemptStarted = millis();
    return;
  }

  best->tried = true;
  attemptStarted = millis();
  netState = NetState::Connecting;
  const char *password = best->open || !best->password.length() ? nullptr : best->password.c_str();
  WiFi.begin(best->ssid.c_str(), password, best->channel, best->bssid);
}

static void wifiConnected(uint32_t now)
{
  // R6: show the address and a QR code (not for a time-only sync)
  if(activeNetMode != NET_SYNC) wifiPopupShow();
  WiFi.scanDelete();
  WiFi.setAutoReconnect(true);
  timeSynchronized.store(false);
  esp_sntp_set_time_sync_notification_cb([](struct timeval *) {
    timeSynchronized.store(true);
  });
  esp_sntp_set_sync_interval(4 * 60 * 60 * 1000);
  // Three servers so one blocked or slow pool does not leave the clock unset
  // The last one is Cloudflare by IP address, so time still works if DNS does not
  configTime(0, 0, "atsmini.pool.ntp.org", "time.cloudflare.com", "162.159.200.123");
  httpTimeTried = 0;
  httpTimeResult = -1;
  timeSyncDiag[0] = 0;
  attemptStarted = now;
  netState = NetState::Online;
  if(activeNetMode == NET_SYNC)
    statusShow("Synchronizing time...", nullptr, 0);
  else
    statusShow(("Connected to WiFi network (" + WiFi.SSID() + ")").c_str(),
               (WiFi.localIP().toString() + " or " + receiverHostname(receiverName) + ".local").c_str());
}

static void wifiConnectionFailed()
{
  if(activeNetMode == NET_SYNC)
    netStop();
  else
  {
    netState = NetState::Idle;
    esp_wifi_scan_stop();
    WiFi.disconnect();
    WiFi.scanDelete();
  }
  // R9: say why, so a report tells what happened
  const char *why = !scanOk ? "Wi-Fi scan did not work" :
                    !savedSeen ? "Saved network not found" : "Saved network did not answer";
  if(activeNetMode == NET_AP_CONNECT)
    statusShow(why, ("AP: " + receiverName + " at 10.1.1.1").c_str());
  else
    statusShow("No WiFi connection", why);
}

//
// Fallback clock source: the Date header of a plain HTTP reply.
// Accurate to about a second, enough for the display clock and EiBi schedules.
//
static bool httpTimeSync(uint32_t *epochOut)
{
  // The second address is an IP literal: it works even when DNS is broken
  static const char *urls[] = {
    "http://www.google.com/generate_204",
    "http://1.1.1.1/",
  };
  static const char *headers[] = { "Date" };
  int codes[2] = { 0, 0 };

  for(int i = 0 ; i < 2 ; i++)
  {
    HTTPClient http;
    http.setTimeout(4000);
    http.setConnectTimeout(4000);
    if(!http.begin(urls[i])) continue;
    http.setUserAgent(getUserAgent());
    http.collectHeaders(headers, 1);
    // Any reply carries a Date header, including the redirect from 1.1.1.1
    codes[i] = http.sendRequest("HEAD");
    String date = http.header("Date");
    http.end();

    uint32_t epoch;
    if(codes[i] > 0 && httpDateToEpoch(date.c_str(), &epoch))
    {
      // Set by the main loop: this runs in the background task
      *epochOut = epoch;
      return(true);
    }
  }

  // Shown on failure: DNS server, whether it resolves names, and the web results
  IPAddress ip;
  bool dnsOk = WiFi.hostByName("pool.ntp.org", ip) == 1;
  snprintf(timeSyncDiag, sizeof(timeSyncDiag), "DNS %s %s, web %d/%d",
    WiFi.dnsIP(0).toString().c_str(), dnsOk ? "ok" : "fail", codes[0], codes[1]);
  return(false);
}
