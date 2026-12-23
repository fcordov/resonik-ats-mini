#ifndef WSPRNET_H
#define WSPRNET_H

// RESONIK R11: spots of the WSPR page to wsprnet.org, as WSJT-X does it: one
// HTTP POST of a web form to http://wsprnet.org/post/ for every spot.
//
// The request builder is a pure function (host tested); the queue, the sender
// job and the setting are in WsprNet.cpp.

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

typedef struct
{
  char call[7];         // Sender
  char grid[5];
  int8_t dbm;
  int8_t drift;         // Hz over the transmission
  int16_t snr;          // dB in 2500 Hz
  int16_t dt;           // Tenths of a second
  uint32_t hz;          // Dial frequency plus audio frequency, Hz
  uint32_t t;           // Start of the two minute window, UTC seconds
} WsprSpot;

// The body of the form for one spot. Fields as WSJT-X sends them: the
// receiver's dial frequency and the sender's frequency in MHz with six
// decimals, the date as yymmdd and the time as hhmm of the window start, mode
// 2 for WSPR-2. Returns the length (0 if cap is too small).
static inline size_t wsprNetBody(char *out, size_t cap, const WsprSpot &s, const char *rcall, const char *rgrid,
                                 uint32_t dialHz, const char *version)
{
  time_t t = (time_t)s.t;
  struct tm tm;
  gmtime_r(&t, &tm);
  int n = snprintf(out, cap,
    "function=wspr&date=%02d%02d%02d&time=%02d%02d&sig=%d&dt=%d.%d&drift=%d&tqrg=%u.%06u&tcall=%s&tgrid=%s&dbm=%d&version=%s&rcall=%s&rgrid=%s&rqrg=%u.%06u&mode=2",
    tm.tm_year % 100, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min,
    (int)s.snr,
    s.dt < 0 ? 0 : s.dt / 10, s.dt < 0 ? 0 : s.dt % 10,                      // Overwritten below for negative values
    (int)s.drift, (unsigned)(s.hz / 1000000u), (unsigned)(s.hz % 1000000u),
    s.call, s.grid, (int)s.dbm, version, rcall, rgrid,
    (unsigned)(dialHz / 1000000u), (unsigned)(dialHz % 1000000u));
  if(n <= 0 || (size_t)n >= cap) return(0);
  if(s.dt < 0)
  {
    // Negative DT: "-0.8" (the format above cannot write the sign of -0.x)
    char dtbuf[16];
    snprintf(dtbuf, sizeof(dtbuf), "-%d.%d", (-s.dt) / 10, (-s.dt) % 10);
    char *p = strstr(out, "&dt=");
    char *e = p ? strchr(p + 1, '&') : nullptr;
    if(!p || !e) return(0);
    char tail[320];
    snprintf(tail, sizeof(tail), "%s", e);
    n = snprintf(p, cap - (p - out), "&dt=%s%s", dtbuf, tail);
    if(n <= 0 || (size_t)n >= cap - (p - out)) return(0);
    return(strlen(out));
  }
  return((size_t)n);
}

extern uint8_t wsprNetIdx;                       // Setting: 0 Off, 1 At exit, 2 Live
extern const char *const wsprNetDesc[3];

bool wsprNetReady();                             // On, with a callsign and a locator
void wsprNetAdd(const char *call, const char *grid, int dbm, int drift, int snr, float dt, float audioHz,
                uint32_t windowStart, uint32_t dialHz);   // From the WSPR decode task
int wsprNetPending();
uint32_t wsprNetSentTotal();
bool wsprNetSendWanted();                        // Spots waiting, Wi-Fi may be used for them
bool wsprNetBreakWanted();                       // Live: worth pausing for a send
void wsprNetBreakFailed();                       // The pause found no network: try later
void wsprNetSendJob();                           // In the network job task
bool wsprNetTick();                              // From the main loop: says how a send went

#endif // WSPRNET_H
