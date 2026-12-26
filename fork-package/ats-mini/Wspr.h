#ifndef WSPR_H
#define WSPR_H

// RESONIK R11: WSPR on the FT8 page. The audio worker in Ft8.cpp feeds the
// samples of each two minute window to wsprFeed(); at the end of a window it
// is handed over to a decode task (it needs half a minute of computing) while
// the next window is collected. Decoded spots come back through a callback.
// The decoder itself is WsprRx.h.

#include "WsprRx.h"

typedef void (*WsprSpotFn)(const Wspr::Spot *spots, int n, uint32_t windowStart, uint32_t dialHz);

bool wsprOpen(int rate, WsprSpotFn onSpots);     // Memory and the decode task; false if out of memory
void wsprBegin(bool whole);                       // A window's collection starts (1 s before the even minute); whole: from its very start
void wsprFeed(const int16_t *s, uint32_t n);      // Audio of the window, in order
void wsprWindowDone(uint32_t windowStart, uint32_t dialHz);   // The window is over: decode it if it was collected whole
bool wsprBusy();                                  // Decode running (or waiting to)
int wsprCollected();                              // Baseband samples of the window so far
bool wsprWaterfallRow(uint8_t *row, int n);       // A new waterfall row from the baseband (levels 0..255, n pixels over 1400..1600 Hz)

#endif
