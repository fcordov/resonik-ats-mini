#ifndef PSKREPORTER_H
#define PSKREPORTER_H

// RESONIK R10: PSK Reporter. Spots of the stations the FT8 and FT4 page
// decodes are sent to pskreporter.info, the way WSJT-X does it: IPFIX
// datagrams (RFC 5101) to report.pskreporter.info, UDP port 4739. The format
// is described at https://pskreporter.info/pskdev.html
//
// Pure helpers here (no Arduino, host tested): who sent a message, the
// one-per-hour repeat check and the datagram builder. The queue, the sender
// and the Callsign editor are in PskReporter.cpp.

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <ctype.h>

#define PSK_CALL_MAX       12     // Characters of a callsign, without the NUL
#define PSK_DATAGRAM_MAX   1200   // Bytes of a datagram, well inside one Ethernet frame
#define PSK_REPEAT_S       3600   // The same station on the same channel is reported once an hour

typedef struct
{
  char call[PSK_CALL_MAX + 1];    // Callsign of the sender
  char grid[5];                   // Its locator when the message had one, else ""
  int8_t snr;                     // dB
  uint8_t kind;                   // 0 FT8, 1 FT4
  uint32_t hz;                    // Dial frequency plus audio frequency, Hz
  uint32_t t;                     // When the transmission started, UTC seconds
} PskSpot;

// A callsign as PSK Reporter wants it: capitals, digits and '/', three to
// twelve characters, at least one letter and one digit, no '/' at the ends
static inline bool pskCallValid(const char *s)
{
  size_t n = strlen(s);
  if(n < 3 || n > PSK_CALL_MAX) return(false);
  bool letter = false, digit = false;
  for(size_t i = 0 ; i < n ; i++)
  {
    char c = s[i];
    if(c >= 'A' && c <= 'Z') letter = true;
    else if(c >= '0' && c <= '9') digit = true;
    else if(c != '/' || i == 0 || i == n - 1) return(false);
  }
  return(letter && digit);
}

// The four-character locator of a message ("FN42"); RR73 is not one
static inline bool pskGridValid(const char *s)
{
  if(strlen(s) != 4) return(false);
  if(s[0] < 'A' || s[0] > 'R' || s[1] < 'A' || s[1] > 'R') return(false);
  if(s[2] < '0' || s[2] > '9' || s[3] < '0' || s[3] > '9') return(false);
  return(strcmp(s, "RR73") != 0);
}

// What may stand between CQ and the callsign: DX, two to four letters, or three digits
static inline bool pskCqModifier(const char *s)
{
  size_t n = strlen(s);
  if(n == 3 && isdigit((unsigned char)s[0]) && isdigit((unsigned char)s[1]) && isdigit((unsigned char)s[2])) return(true);
  if(n < 2 || n > 4) return(false);
  for(size_t i = 0 ; i < n ; i++) if(s[i] < 'A' || s[i] > 'Z') return(false);
  return(true);
}

// Who sent a decoded message, and the locator it carries, the way WSJT-X
// works it out for PSK Reporter:
//   CQ [DX|NA|POTA|123] CALL [GRID]   the sender is CALL
//   TO FROM [GRID|report|RR73|73]     the sender is FROM
// Hashed callsigns (<...>) are not reported as senders. Returns false for
// anything else (free text, telemetry, odd messages). call has room for
// PSK_CALL_MAX + 1 characters, grid for 5; grid is "" when there is none.
static inline bool pskSender(const char *text, char *call, char *grid)
{
  char tok[4][PSK_CALL_MAX + 3];
  int n = 0;
  const char *p = text;
  while(n < 4)
  {
    while(*p == ' ') p++;
    if(!*p) break;
    size_t len = 0;
    while(p[len] && p[len] != ' ') len++;
    if(len >= sizeof(tok[0])) { strcpy(tok[n], "#"); }     // Too long for any callsign: never valid
    else
    {
      for(size_t i = 0 ; i < len ; i++) tok[n][i] = toupper((unsigned char)p[i]);
      tok[n][len] = 0;
    }
    n++;
    p += len;
  }
  grid[0] = 0;
  if(n < 2) return(false);

  int ci;
  if(!strcmp(tok[0], "CQ") || !strcmp(tok[0], "DE") || !strcmp(tok[0], "QRZ"))
  {
    if(pskCallValid(tok[1])) ci = 1;
    else if(n > 2 && pskCqModifier(tok[1]) && pskCallValid(tok[2])) ci = 2;
    else return(false);
  }
  else
  {
    // TO FROM: the first is a callsign or a hashed one, the second the sender
    if(!(pskCallValid(tok[0]) || tok[0][0] == '<') || !pskCallValid(tok[1])) return(false);
    ci = 1;
  }
  strcpy(call, tok[ci]);
  if(ci + 1 < n && pskGridValid(tok[ci + 1])) strcpy(grid, tok[ci + 1]);
  return(true);
}

//
// Repeats: a station is reported once an hour per channel (a channel is one
// band in one mode), as the PSK Reporter notes ask. A small table of hashes.
//
typedef struct { uint32_t key; uint32_t t; } PskSeen;

static inline uint32_t pskKey(const char *call, uint8_t channel)
{
  uint32_t h = 2166136261u;
  for( ; *call ; call++) { h ^= (uint8_t)*call; h *= 16777619u; }
  h ^= channel; h *= 16777619u;
  return(h ? h : 1);                    // 0 marks a free entry
}

// True if this was already reported less than an hour ago; otherwise it is
// remembered (at time t) and false comes back
static inline bool pskSeenBefore(PskSeen *tab, int n, uint32_t key, uint32_t t)
{
  for(int i = 0 ; i < n ; i++)
    if(tab[i].key == key)
    {
      if(t - tab[i].t < PSK_REPEAT_S) return(true);
      tab[i].t = t;
      return(false);
    }
  int victim = 0;
  for(int i = 0 ; i < n ; i++)
  {
    if(!tab[i].key) { victim = i; break; }
    if(tab[i].t < tab[victim].t) victim = i;
  }
  tab[victim].key = key;
  tab[victim].t = t;
  return(false);
}

//
// The datagram (https://pskreporter.info/pskdev.html, "Cookie Cutter"). All
// numbers are big endian. Header, then (now and then) the two record format
// descriptors, then the receiver record and the sender records, each padded
// with zeros to a multiple of four bytes.
//
#define PSK_TEMPLATE_RX    0x9992     // Receiver: callsign, locator, decoding software
#define PSK_TEMPLATE_TX    0x9996     // Sender: callsign, frequency, SNR, mode, source, locator, time

static const uint8_t pskRxDescriptor[] =
{
  0x00, 0x03, 0x00, 0x24, 0x99, 0x92, 0x00, 0x03, 0x00, 0x01,
  0x80, 0x02, 0xFF, 0xFF, 0x00, 0x00, 0x76, 0x8F,     // receiverCallsign
  0x80, 0x04, 0xFF, 0xFF, 0x00, 0x00, 0x76, 0x8F,     // receiverLocator
  0x80, 0x08, 0xFF, 0xFF, 0x00, 0x00, 0x76, 0x8F,     // decodingSoftware
  0x00, 0x00
};

static const uint8_t pskTxDescriptor[] =
{
  0x00, 0x02, 0x00, 0x3C, 0x99, 0x96, 0x00, 0x07,
  0x80, 0x01, 0xFF, 0xFF, 0x00, 0x00, 0x76, 0x8F,     // senderCallsign
  0x80, 0x05, 0x00, 0x04, 0x00, 0x00, 0x76, 0x8F,     // frequency, 4 bytes
  0x80, 0x06, 0x00, 0x01, 0x00, 0x00, 0x76, 0x8F,     // sNR, 1 byte
  0x80, 0x0A, 0xFF, 0xFF, 0x00, 0x00, 0x76, 0x8F,     // mode
  0x80, 0x0B, 0x00, 0x01, 0x00, 0x00, 0x76, 0x8F,     // informationSource, 1 byte
  0x80, 0x03, 0xFF, 0xFF, 0x00, 0x00, 0x76, 0x8F,     // senderLocator
  0x00, 0x96, 0x00, 0x04                              // flowStartSeconds, 4 bytes
};

static inline const char *pskModeName(uint8_t kind) { return(kind == 1 ? "FT4" : "FT8"); }

static inline size_t pskStrSize(const char *s) { size_t n = strlen(s); return(1 + (n > 254 ? 254 : n)); }
static inline size_t pskPad4(size_t n) { return((n + 3) & ~(size_t)3); }

static inline void pskPut16(uint8_t *&p, uint16_t v) { *p++ = (uint8_t)(v >> 8); *p++ = (uint8_t)v; }
static inline void pskPut32(uint8_t *&p, uint32_t v) { pskPut16(p, (uint16_t)(v >> 16)); pskPut16(p, (uint16_t)v); }
static inline void pskPutStr(uint8_t *&p, const char *s)
{
  size_t n = strlen(s);
  if(n > 254) n = 254;
  *p++ = (uint8_t)n;
  memcpy(p, s, n);
  p += n;
}

static inline size_t pskSpotSize(const PskSpot &s)
{
  return(pskStrSize(s.call) + 4 + 1 + pskStrSize(pskModeName(s.kind)) + 1 + pskStrSize(s.grid) + 4);
}

// Builds one datagram into buf (cap bytes) holding as many of the n spots as
// fit, in order. now is the time of sending, seq the number of reports sent
// before this datagram, id the random number that stays the same for the
// session. templates: put the record format descriptors in. Returns the
// length, or 0 if not even one spot fits; *used is how many spots went in.
static inline size_t pskBuildDatagram(uint8_t *buf, size_t cap, uint32_t now, uint32_t seq, uint32_t id,
                                      const char *rxCall, const char *rxLoc, const char *software,
                                      bool templates, const PskSpot *spots, size_t n, size_t *used)
{
  *used = 0;
  size_t rxSize = pskPad4(4 + pskStrSize(rxCall) + pskStrSize(rxLoc) + pskStrSize(software));
  size_t fixed = 16 + (templates ? sizeof(pskRxDescriptor) + sizeof(pskTxDescriptor) : 0) + rxSize + 4;
  size_t body = 0, k = 0;
  while(k < n && fixed + pskPad4(body + pskSpotSize(spots[k])) <= cap) body += pskSpotSize(spots[k++]);
  if(!k) return(0);

  uint8_t *p = buf;
  pskPut16(p, 0x000A);                  // IPFIX version 10
  pskPut16(p, 0);                       // Length, filled in below
  pskPut32(p, now);
  pskPut32(p, seq);
  pskPut32(p, id);
  if(templates)
  {
    memcpy(p, pskRxDescriptor, sizeof(pskRxDescriptor)); p += sizeof(pskRxDescriptor);
    memcpy(p, pskTxDescriptor, sizeof(pskTxDescriptor)); p += sizeof(pskTxDescriptor);
  }

  uint8_t *rx = p;                      // Receiver record
  pskPut16(p, PSK_TEMPLATE_RX);
  pskPut16(p, (uint16_t)rxSize);
  pskPutStr(p, rxCall);
  pskPutStr(p, rxLoc);
  pskPutStr(p, software);
  while((size_t)(p - rx) < rxSize) *p++ = 0;

  uint8_t *tx = p;                      // Sender records
  pskPut16(p, PSK_TEMPLATE_TX);
  pskPut16(p, (uint16_t)(4 + pskPad4(body)));
  for(size_t i = 0 ; i < k ; i++)
  {
    pskPutStr(p, spots[i].call);
    pskPut32(p, spots[i].hz);
    *p++ = (uint8_t)spots[i].snr;
    pskPutStr(p, pskModeName(spots[i].kind));
    *p++ = 1;                           // Automatically extracted
    pskPutStr(p, spots[i].grid);
    pskPut32(p, spots[i].t);
  }
  while((size_t)(p - tx) < 4 + pskPad4(body)) *p++ = 0;

  size_t len = (size_t)(p - buf);
  buf[2] = (uint8_t)(len >> 8);
  buf[3] = (uint8_t)len;
  *used = k;
  return(len);
}

//
// Firmware side (PskReporter.cpp)
//
extern uint8_t pskRepIdx;                       // Setting: 0 Off, 1 At exit, 2 Live
extern const char *const pskRepDesc[3];
extern char pskCallsign[PSK_CALL_MAX + 1];      // "" (not set) or "EP2MHB"

bool pskReady();                                // On, with a callsign and a locator
void pskNotice(bool haveClock);                 // FT8 page opened: say if spots will not be reported
void pskAddDecode(const char *text, int snr, uint32_t audioHz, uint32_t dialHz,
                  uint8_t kind, uint8_t channel, uint32_t slotStart);   // From the FT8 worker
// "Live": now and then the FT8 page stops decoding for as long as the send takes
bool pskLiveWanted(bool haveClock);             // Time for a pause (and one is useful)
void pskBreak(bool on);                         // The page started / ended a pause
bool pskBreakActive();                          // CwAudio.cpp: bring Wi-Fi up for the pause
bool pskBreakDone();                            // The send job has run
void pskBreakFinished();                        // A send job made for a pause has run (WSPRnet too)
void pskBreakFailed();                          // The pause ran out of time: try again later
uint32_t pskSentTotal();                        // Spots sent since power on
int pskPending();                               // Spots waiting to be sent
bool pskSendWanted();                           // Spots waiting, the five minutes are up, Wi-Fi may be used
void pskSendJob();                              // In the network job task: sends what is waiting
bool pskTick();                                 // From the main loop: says how a send went

// The Callsign editor page (as the Locator page)
void callsignOpen();
void callsignTurn(int enc);
void callsignClick(bool shortPress);
void drawCallsign();

#endif // PSKREPORTER_H
