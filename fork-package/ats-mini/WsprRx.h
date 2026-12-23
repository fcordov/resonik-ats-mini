#ifndef WSPRRX_H
#define WSPRRX_H

// RESONIK R11: WSPR receiver. Written for this firmware from the published
// protocol description (WSPR-2: 4-FSK, 1.4648 baud, 162 symbols, a rate 1/2
// constraint length 32 convolutional code, 50 bit message); no code of other
// WSPR decoders is used. Pure C++, no Arduino calls, so it is tested on a
// computer against recordings and simulated signals.
//
//   FrontEnd   audio (6 or 12 kHz) -> complex baseband at 375 Hz, 1500 Hz at 0
//   Decoder    one 120 s window of baseband -> messages
//
// A window: the buffer starts 1 s before the even minute and holds 120 s
// (45000 samples), so a transmission (it starts 1 s into the minute) begins at
// sample 750 give or take the clock error.

#include <stdint.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#ifdef WSPR_DEBUG
#include <stdio.h>
#endif

namespace Wspr
{
  static const int   FS      = 375;       // Baseband rate: 256 samples per symbol
  static const int   SYM     = 256;
  static const int   NSYM    = 162;
  static const int   NBITS   = 81;        // 50 message bits and 31 tail bits
  static const int   WIN     = 45000;     // Samples in a window buffer (120 s)
  static const int   NOMINAL = 750;       // Where a transmission begins at DT 0
  static const int   SPAN    = NSYM * SYM;  // 41472 samples, 110.6 s
  static const float DF      = 375.0f / 256.0f;   // Tone spacing and bin width, Hz

  struct Cplx16 { int16_t i, q; };

  // The sync vector: bit 0 of each channel symbol (tone = sync + 2 * data)
  static const uint8_t SYNC[NSYM] =
  {
    1,1,0,0,0,0,0,0,1,0,0,0,1,1,1,0,0,0,1,0,0,1,0,1,1,1,1,0,0,0,0,0,0,0,1,0,0,1,0,1,
    0,0,0,0,0,0,1,0,1,1,0,0,1,1,0,1,0,0,0,1,1,0,1,0,0,0,0,1,1,0,1,0,1,0,1,0,1,0,0,1,
    0,0,1,0,1,1,0,0,0,1,1,0,1,0,1,0,0,0,1,0,0,0,0,0,1,0,0,1,0,0,1,1,1,0,1,1,0,0,1,1,
    0,1,0,0,0,1,1,1,0,0,0,0,0,1,0,1,0,0,1,1,0,0,0,0,0,0,0,1,1,0,1,0,1,1,0,0,0,1,1,0,
    0,0
  };

  // Sync correlation weights: +1 / -1 for sync 1 / 0 with the mean taken out,
  // so a steady carrier (equal power in every symbol) correlates to zero
  struct SyncWeights
  {
    float w[NSYM];
    SyncWeights()
    {
      float mean = 0;
      for(int i = 0 ; i < NSYM ; i++) mean += SYNC[i] ? 1.0f : -1.0f;
      mean /= NSYM;
      for(int i = 0 ; i < NSYM ; i++) w[i] = (SYNC[i] ? 1.0f : -1.0f) - mean;
    }
  };
  static const SyncWeights SW;

  static const uint32_t POLY1 = 0xF2D05351u, POLY2 = 0xE4613C47u;

  static inline int parity32(uint32_t x) { x ^= x >> 16; x ^= x >> 8; x ^= x >> 4; x ^= x >> 2; x ^= x >> 1; return(x & 1); }
  static inline int bitrev8(int i) { int r = 0; for(int b = 0 ; b < 8 ; b++) if(i & (1 << b)) r |= 1 << (7 - b); return(r); }

  // Message bits (50 + 31 zeros) -> the 162 channel symbols 0..3
  static inline void encode(const uint8_t *bits81, uint8_t *tones)
  {
    uint8_t c[NSYM];
    uint32_t reg = 0;
    for(int i = 0 ; i < NBITS ; i++)
    {
      reg = (reg << 1) | bits81[i];
      c[2 * i] = parity32(reg & POLY1);
      c[2 * i + 1] = parity32(reg & POLY2);
    }
    int p = 0;
    for(int i = 0 ; i < 256 ; i++)
    {
      int j = bitrev8(i);
      if(j < NSYM) { tones[j] = SYNC[j] + 2 * c[p]; p++; }
    }
  }

  //
  // Messages (type 1: callsign, 4 character locator, power)
  //
  static inline int charVal(char c) { return(c >= '0' && c <= '9' ? c - '0' : c >= 'A' && c <= 'Z' ? c - 'A' + 10 : 36); }

  // For the tests and for knowing what a message looks like on the air
  static inline bool pack(const char *call, const char *grid, int dbm, uint8_t *bits81)
  {
    char c[7] = "      ";
    size_t n = strlen(call);
    if(n < 3 || n > 6) return(false);
    if(call[2] >= '0' && call[2] <= '9') memcpy(c, call, n);
    else if(call[1] >= '0' && call[1] <= '9') memcpy(c + 1, call, n);
    else return(false);
    uint32_t a = charVal(c[0]);
    a = a * 36 + charVal(c[1]);
    a = a * 10 + charVal(c[2]);
    for(int k = 3 ; k < 6 ; k++) a = a * 27 + (c[k] == ' ' ? 26 : c[k] - 'A');
    uint32_t g = (179 - 10 * (grid[0] - 'A') - (grid[2] - '0')) * 180 + 10 * (grid[1] - 'A') + (grid[3] - '0');
    uint32_t m = g * 128 + dbm + 64;
    for(int i = 0 ; i < 28 ; i++) bits81[i] = (a >> (27 - i)) & 1;
    for(int i = 0 ; i < 22 ; i++) bits81[28 + i] = (m >> (21 - i)) & 1;
    memset(bits81 + 50, 0, 31);
    return(true);
  }

  static inline bool validPower(int dbm) { return(dbm >= 0 && dbm <= 60 && (dbm % 10 == 0 || dbm % 10 == 3 || dbm % 10 == 7)); }

  // Type 1 message from the 50 bits; false for anything else (compound
  // callsigns and hashed ones are not decoded) or if it does not look right
  static inline bool unpack(const uint8_t *bits, char *call, char *grid, int *dbm)
  {
    uint32_t a = 0, m = 0;
    for(int i = 0 ; i < 28 ; i++) a = (a << 1) | bits[i];
    for(int i = 0 ; i < 22 ; i++) m = (m << 1) | bits[28 + i];
    if(a >= 262177560u) return(false);
    uint32_t ng = m >> 7;
    int p = (int)(m & 127) - 64;
    if(ng >= 32400 || !validPower(p)) return(false);

    char c[7];
    uint32_t t = a;
    for(int k = 5 ; k >= 3 ; k--) { int v = t % 27; t /= 27; c[k] = v == 26 ? ' ' : 'A' + v; }
    int d = t % 10; t /= 10;
    c[2] = '0' + d;
    int v2 = t % 36; t /= 36;
    c[1] = v2 < 10 ? '0' + v2 : 'A' + v2 - 10;
    if(t > 36) return(false);
    c[0] = t == 36 ? ' ' : t < 10 ? '0' + t : 'A' + t - 10;
    c[6] = 0;
    // Trim; letters only after the digit, spaces only at the end
    int s = 0, e = 6;
    if(c[0] == ' ') s = 1;
    while(e > s && c[e - 1] == ' ') e--;
    if(e - s < 3) return(false);
    for(int k = 3 ; k < e ; k++) if(c[k] == ' ' || c[k] < 'A' || c[k] > 'Z') return(false);
    if(s == 0 && c[1] == ' ') return(false);
    memcpy(call, c + s, e - s); call[e - s] = 0;

    uint32_t gg = ng;
    int gd = gg % 10; gg /= 10;
    int gb = gg % 18; gg /= 18;
    int ga10 = 179 - (int)gg;               // 10 * a + c
    if(ga10 < 0) return(false);
    int ga = ga10 / 10, gc = ga10 % 10;
    if(ga > 17) return(false);
    grid[0] = 'A' + ga; grid[1] = 'A' + gb; grid[2] = '0' + gc; grid[3] = '0' + gd; grid[4] = 0;
    *dbm = p;
    return(true);
  }

  //
  // Front end: audio at 6000 or 12000 Hz -> baseband at 375 Hz. The 1500 Hz
  // centre of the WSPR band is mixed to 0 and a long windowed-sinc filter
  // (passes +-110 Hz, stops from +-255 Hz) decimates by fs/375. Output m is
  // centred on input sample m * D of the first sample fed after reset().
  //
  class FrontEnd
  {
  public:
    static const int MAXD = 32;
    static const int MAXL = 16 * MAXD + 1;          // Taps at D = 32
    static const int HIST = 1024;                   // Power of two, >= MAXL

    void init(int fs)
    {
      d = fs / FS;
      if(d != 16 && d != 32) d = 16;
      this->fs = fs;
      len = 16 * d + 1;
      half = len / 2;
      // Blackman windowed sinc, cut-off 180 Hz
      float fc = 180.0f / fs, sum = 0;
      for(int k = 0 ; k < len ; k++)
      {
        float x = k - half;
        float s = x == 0 ? 2 * fc : sinf(2 * (float)M_PI * fc * x) / ((float)M_PI * x);
        float w = 0.42f - 0.5f * cosf(2 * (float)M_PI * k / (len - 1)) + 0.08f * cosf(4 * (float)M_PI * k / (len - 1));
        h[k] = s * w;
        sum += h[k];
      }
      for(int k = 0 ; k < len ; k++) h[k] /= sum;
      // 1500 Hz is fs / 4 at 6 kHz and fs / 8 at 12 kHz
      int period = fs / 1500;
      for(int k = 0 ; k < period ; k++)
      {
        cs[k] = cosf(2 * (float)M_PI * k / period);
        sn[k] = -sinf(2 * (float)M_PI * k / period);
      }
      reset();
    }

    void reset() { n = 0; nextOut = 0; memset(re, 0, sizeof(re)); memset(im, 0, sizeof(im)); }

    // Returns the number of baseband samples written to out
    int feed(const int16_t *in, int count, Cplx16 *out, int maxOut, float gain = 4.0f)
    {
      int produced = 0;
      int period = fs / 1500;
      for(int s = 0 ; s < count ; s++, n++)
      {
        int ph = n % period;
        re[n & (HIST - 1)] = in[s] * cs[ph];
        im[n & (HIST - 1)] = in[s] * sn[ph];
        // Output m needs input up to m * d + half
        while((int64_t)nextOut * d + half <= n)
        {
          if(produced >= maxOut) return(produced);
          int64_t centre = (int64_t)nextOut * d;
          float sr = 0, si = 0;
          for(int k = 0 ; k < len ; k++)
          {
            int64_t idx = centre + k - half;
            if(idx < 0) continue;
            sr += h[k] * re[idx & (HIST - 1)];
            si += h[k] * im[idx & (HIST - 1)];
          }
          sr *= gain; si *= gain;
          out[produced].i = (int16_t)(sr > 32767 ? 32767 : sr < -32768 ? -32768 : sr);
          out[produced].q = (int16_t)(si > 32767 ? 32767 : si < -32768 ? -32768 : si);
          produced++;
          nextOut++;
        }
      }
      return(produced);
    }

    int decimation() const { return(d); }

  private:
    int d = 32, fs = 12000, len = 513, half = 256;
    int64_t n = 0, nextOut = 0;
    float h[MAXL];
    float cs[8], sn[8];
    float re[HIST], im[HIST];
  };

  //
  // Decoder
  //
  struct Spot
  {
    char call[7];
    char grid[5];
    int8_t dbm;
    int16_t snr;          // dB in 2500 Hz
    float dt;             // s
    float freq;           // Hz, audio, centre of the four tones
    int8_t drift;         // Hz over the transmission
  };

  // Memory for one decode, in PSRAM on the radio
  struct Work
  {
    static const int FR = 176;                // Frames per phase
    static const int BINS = 145;              // Baseband bins -72 .. +72
    static const int ND = 7;                  // Drifts -3 .. +3 Hz
    static const int NS = 8;                  // Start positions per phase
    static const int NB = 138;                // Tone 0 bins -68 .. +69
    float pw[FR * BINS];
    float met[4 * NS * NB * ND];
  };

  struct Cand { float score; int s0; int b; int drift; };

  class Decoder
  {
  public:
    Decoder() { fftInit(); }

    // One window in bb (WIN samples), at most 16 messages. The window is
    // changed: decoded signals are subtracted from it, and a second search
    // then finds what they were hiding.
    int decode(Cplx16 *bb, Work *work, Spot *out, int maxOut, int maxCand = 80, int fanoCycles = 60000, int passes = 2)
    {
      x = bb;
      if(maxOut > MAXTRK) maxOut = MAXTRK;
      int found = 0;
      for(int pass = 0 ; pass < passes && found < maxOut ; pass++)
      {
        Cand cand[KEEP];
        int nc = search(work, cand, maxCand);
        int before = found;
        for(int ci = 0 ; ci < nc && found < maxOut ; ci++)
        {
          if(yield) yield();
          // One that sits on a signal already decoded is only its sidelobes
          bool onDecoded = false;
          if(pass == 0)
            for(int k = 0 ; k < found ; k++)
              if(fabsf(cand[ci].b * DF - (out[k].freq - 1500.0f - 1.5f * DF)) < 4.0f) onDecoded = true;
          if(onDecoded) continue;
          Spot sp;
          Track tk;
          if(!tryCandidate(cand[ci], sp, fanoCycles, &tk)) continue;
          bool dup = false;
          for(int k = 0 ; k < found ; k++)
            if(!strcmp(out[k].call, sp.call) && !strcmp(out[k].grid, sp.grid) && fabsf(out[k].freq - sp.freq) < 4.0f)
            {
              dup = true;
              if(sp.snr > out[k].snr) out[k] = sp;
            }
          if(!dup) { out[found] = sp; trk[found] = tk; found++; }
        }
        if(found == before) break;
        for(int k = before ; k < found ; k++) subtract(trk[k]);
      }
      return(found);
    }

  private:
    static const int KEEP = 96;
    static const int MAXTRK = 16;
    struct Track { int s0; float f0, dr; uint8_t tones[NSYM]; };
    Track trk[MAXTRK];

    // Coarse search of one window: candidates, strongest first
    int search(Work *w, Cand *cand, int maxCand)
    {
      int nc = 0;
      float sum = 0, sum2 = 0;
      int cnt = 0;
      // Sync correlation over time, frequency and drift
      const int hop = 64;
      // Noise level of every bin: its median over the window. A steady strong
      // tone (a carrier in the band) is then 1 in all frames instead of
      // swamping the sync correlation with its small fluctuations.
      for(int j = 0 ; j < Work::FR ; j++)
      {
        int s = j * SYM;
        float *row = w->pw + j * Work::BINS;
        if(s + SYM > WIN) { for(int k = 0 ; k < Work::BINS ; k++) row[k] = 0; continue; }
        spectrum(s, row);
      }
      int nfr = 0;
      while(nfr < Work::FR && nfr * SYM + SYM <= WIN) nfr++;
      for(int k = 0 ; k < Work::BINS ; k++)
      {
        float col[Work::FR];
        for(int j = 0 ; j < nfr ; j++) col[j] = w->pw[j * Work::BINS + k];
        nz[k] = nth(col, nfr, nfr / 2);
        if(nz[k] < 1e-3f) nz[k] = 1e-3f;
      }
      for(int phase = 0 ; phase < 4 ; phase++)
      {
        int off = phase * hop;
        for(int j = 0 ; j < Work::FR ; j++)
        {
          int s = off + j * SYM;
          float *row = w->pw + j * Work::BINS;
          if(s + SYM > WIN) { for(int k = 0 ; k < Work::BINS ; k++) row[k] = 0; continue; }
          spectrum(s, row);
          for(int k = 0 ; k < Work::BINS ; k++) row[k] /= nz[k];
        }
        for(int m = 0 ; m < Work::NS ; m++)
          for(int bi = 0 ; bi < Work::NB ; bi++)
            for(int di = 0 ; di < Work::ND ; di++)
            {
              float v = syncMetric(w, m, bi - 68, di - 3);
              w->met[((phase * Work::NS + m) * Work::NB + bi) * Work::ND + di] = v;
              sum += v; sum2 += v * v; cnt++;
            }
      }
      // Robust spread: a strong station must not hide the weak ones, so the
      // threshold comes from the median and the median absolute deviation of
      // a third of the values (kept in the spectrum memory, now free)
      (void)sum; (void)sum2;
      int ns = 0;
      for(int i = 0 ; i < 4 * Work::NS * Work::NB * Work::ND && ns < Work::FR * Work::BINS ; i += 3) w->pw[ns++] = w->met[i];
      float mean = nth(w->pw, ns, ns / 2);
      for(int i = 0 ; i < ns ; i++) w->pw[i] = fabsf(w->pw[i] - mean);
      float sd = 1.4826f * nth(w->pw, ns, ns / 2);
      if(sd <= 0) return(0);
      // Peaks: best drift of each (start, bin), then local maxima
      for(int phase = 0 ; phase < 4 ; phase++)
        for(int m = 0 ; m < Work::NS ; m++)
          for(int bi = 0 ; bi < Work::NB ; bi++)
          {
            int bestd = 0; float best = -1e30f;
            for(int di = 0 ; di < Work::ND ; di++)
            {
              float v = w->met[((phase * Work::NS + m) * Work::NB + bi) * Work::ND + di];
              if(v > best) { best = v; bestd = di; }
            }
            float z = (best - mean) / sd;
            if(z < 4.0f) continue;
            int s0 = phase * hop + m * SYM;
            if(s0 > 2100) continue;
            addCand(cand, &nc, KEEP, z, s0, bi - 68, bestd - 3);
          }
      // Strongest first
      for(int i = 1 ; i < nc ; i++)
      {
        Cand t = cand[i];
        int j = i - 1;
        while(j >= 0 && cand[j].score < t.score) { cand[j + 1] = cand[j]; j--; }
        cand[j + 1] = t;
      }
      if(nc > maxCand) nc = maxCand;

      return(nc);
    }

    // Takes a decoded signal out of the window: per symbol, the complex
    // amplitude of the tone that was sent, and that tone's waveform removed
    void subtract(const Track &t)
    {
      float c = t.dr / (SPAN / (float)FS);
      float w0 = 2 * (float)M_PI * (t.f0 - 0.5f * t.dr) / FS;
      float dw = 2 * (float)M_PI * c / ((float)FS * FS);
      float zr = 1, zi = 0, wr = cosf(w0), wi = -sinf(w0), ur = cosf(dw), ui = -sinf(dw);
      for(int i = 0 ; i < NSYM ; i++)
      {
        int k = t.tones[i];
        int base = t.s0 + i * SYM;
        // The rotator for this symbol, kept to run through it twice
        float szr = zr, szi = zi, swr = wr, swi = wi;
        float gr = 0, gi = 0;
        for(int n = 0 ; n < SYM ; n++)
        {
          int idx = base + n;
          if(idx >= 0 && idx < WIN)
          {
            float xr = x[idx].i, xi = x[idx].q;
            float yr = xr * zr - xi * zi, yi = xr * zi + xi * zr;         // Mixed to baseband
            // times exp(-j 2 pi k n / SYM)
            gr += yr * tc[k][n] + yi * ts[k][n];
            gi += yi * tc[k][n] - yr * ts[k][n];
          }
          float nr = zr * wr - zi * wi, ni = zr * wi + zi * wr; zr = nr; zi = ni;
          float nwr = wr * ur - wi * ui, nwi = wr * ui + wi * ur; wr = nwr; wi = nwi;
        }
        gr /= SYM; gi /= SYM;
        zr = szr; zi = szi; wr = swr; wi = swi;
        for(int n = 0 ; n < SYM ; n++)
        {
          int idx = base + n;
          if(idx >= 0 && idx < WIN)
          {
            // Model: g * exp(+j theta) * exp(+j 2 pi k n / SYM); exp(+j theta) = conj(z)
            float er = gr * tc[k][n] - gi * ts[k][n], ei = gr * ts[k][n] + gi * tc[k][n];
            float mr = er * zr + ei * zi, mi = ei * zr - er * zi;
            float vr = x[idx].i - mr, vi = x[idx].q - mi;
            x[idx].i = (int16_t)(vr > 32767 ? 32767 : vr < -32768 ? -32768 : vr);
            x[idx].q = (int16_t)(vi > 32767 ? 32767 : vi < -32768 ? -32768 : vi);
          }
          float nr = zr * wr - zi * wi, ni = zr * wi + zi * wr; zr = nr; zi = ni;
          float nwr = wr * ur - wi * ui, nwi = wr * ui + wi * ur; wr = nwr; wi = nwi;
        }
        float mz = 1.0f / sqrtf(zr * zr + zi * zi); zr *= mz; zi *= mz;
        float mw = 1.0f / sqrtf(wr * wr + wi * wi); wr *= mw; wi *= mw;
      }
    }

    // k-th smallest of a[0..n) (quickselect; reorders a)
    static float nth(float *a, int n, int k)
    {
      int lo = 0, hi = n - 1;
      while(lo < hi)
      {
        float pv = a[(lo + hi) / 2];
        int i = lo, j = hi;
        while(i <= j)
        {
          while(a[i] < pv) i++;
          while(a[j] > pv) j--;
          if(i <= j) { float t = a[i]; a[i] = a[j]; a[j] = t; i++; j--; }
        }
        if(k <= j) hi = j; else if(k >= i) lo = i; else break;
      }
      return(a[k]);
    }

    Cplx16 *x = nullptr;
  public:
    // Power of baseband bins -72..+72 of 256 samples at s (Hann window), for a waterfall
    void powerRow(const Cplx16 *src, int s, float *row) { Cplx16 *keep = x; x = const_cast<Cplx16 *>(src); spectrum(s, row); x = keep; }
    long trials = 0, fanoRuns = 0;
    void (*yield)() = nullptr;            // Called between candidates (the radio lets other tasks run)
    int fineRounds = 1;                   // Hill climbs per candidate (each is 18 trials)
  private:
    float nz[Work::BINS];                 // Median power of each coarse bin (Hann window)
    float tw_c[SYM], tw_s[SYM];
    int rev[SYM];
    float tc[4][SYM], ts[4][SYM];         // cos and sin of 2 pi k n / SYM for the four tones
    float pb[NSYM][4];                    // Tone powers of the candidate being tried
    int mt[2][256];                       // Fano branch metrics
    bool ready = false;

    void fftInit()
    {
      if(ready) return;
      for(int k = 0 ; k < SYM ; k++) { tw_c[k] = cosf(2 * (float)M_PI * k / SYM); tw_s[k] = -sinf(2 * (float)M_PI * k / SYM); }
      for(int i = 0 ; i < SYM ; i++) rev[i] = bitrev8(i);
      for(int k = 0 ; k < 4 ; k++)
        for(int n = 0 ; n < SYM ; n++) { tc[k][n] = cosf(2 * (float)M_PI * k * n / SYM); ts[k][n] = sinf(2 * (float)M_PI * k * n / SYM); }
      for(int b = 0 ; b < 2 ; b++) for(int y = 0 ; y < 256 ; y++) mt[b][y] = metric(b, y);
      ready = true;
    }

    // 256 point FFT of x[s .. s+255] (a Hann window keeps strong signals from
    // spreading), power for baseband bins -72 .. +72 into row
    void spectrum(int s, float *row)
    {
      float re[SYM], im[SYM];
      for(int i = 0 ; i < SYM ; i++)
      {
        float wv = 0.5f - 0.5f * tw_c[i];                      // Hann
        re[rev[i]] = x[s + i].i * wv;
        im[rev[i]] = x[s + i].q * wv;
      }
      for(int len = 2 ; len <= SYM ; len <<= 1)
      {
        int step = SYM / len;
        for(int i = 0 ; i < SYM ; i += len)
          for(int k = 0 ; k < len / 2 ; k++)
          {
            float wr = tw_c[k * step], wi = tw_s[k * step];
            int a = i + k, b = a + len / 2;
            float tr = re[b] * wr - im[b] * wi, ti = re[b] * wi + im[b] * wr;
            re[b] = re[a] - tr; im[b] = im[a] - ti;
            re[a] += tr; im[a] += ti;
          }
      }
      for(int k = -72 ; k <= 72 ; k++)
      {
        int bin = (k + SYM) % SYM;
        row[k + 72] = re[bin] * re[bin] + im[bin] * im[bin];
      }
    }

    // Sync correlation of the frames of start position m at tone-0 bin b with
    // a drift of dr Hz over the transmission
    float syncMetric(const Work *w, int m, int b, int dr)
    {
      float acc = 0;
      for(int i = 0 ; i < NSYM ; i++)
      {
        int shift = (int)lroundf(dr * ((i - 80.5f) / 161.0f) / DF);
        int k = b + shift + 72;
        if(k < 0 || k + 3 >= Work::BINS) return(0);
        const float *r = w->pw + (m + i) * Work::BINS + k;
        float d = (r[1] + r[3]) - (r[0] + r[2]);
        acc += SW.w[i] * d;
      }
      return(acc);
    }

    static void addCand(Cand *c, int *n, int cap, float z, int s0, int b, int dr)
    {
      // Neighbours of a better candidate are the same signal
      for(int i = 0 ; i < *n ; i++)
        if(abs(c[i].b - b) <= 1 && abs(c[i].s0 - s0) <= 160)
        {
          if(z > c[i].score) { c[i].score = z; c[i].s0 = s0; c[i].b = b; c[i].drift = dr; }
          return;
        }
      if(*n < cap) { c[*n] = { z, s0, b, dr }; (*n)++; return; }
      int worst = 0;
      for(int i = 1 ; i < *n ; i++) if(c[i].score < c[worst].score) worst = i;
      if(z > c[worst].score) c[worst] = { z, s0, b, dr };
    }

    // Powers of the four tones of every symbol for a start sample, tone-0
    // frequency (Hz from the centre) and drift (Hz over the transmission),
    // mixing with a chirp so that tone 0 sits at 0 Hz
    void tonePowers(int s0, float f0, float drift, float p[NSYM][4])
    {
#ifdef WSPR_COUNT
      trials++;
#endif
      // phase(n) = -2 pi (f0 t + 0.5 c t^2), t = n / FS from the start of the
      // transmission, c = drift / 110.6 s; a second-order rotator
      float c = drift / (SPAN / (float)FS);
      float w0 = 2 * (float)M_PI * (f0 - 0.5f * drift) / FS;      // Frequency at the start: tone 0 at f0 half way
      float dw = 2 * (float)M_PI * c / ((float)FS * FS);
      float zr = 1, zi = 0;                                       // Rotator
      float wr = cosf(w0), wi = -sinf(w0);                        // Per sample step
      float ur = cosf(dw), ui = -sinf(dw);                        // Change of the step
      for(int i = 0 ; i < NSYM ; i++)
      {
        float a0r = 0, a0i = 0, a1r = 0, a1i = 0, a2r = 0, a2i = 0, a3r = 0, a3i = 0;
        int base = s0 + i * SYM;
        for(int n = 0 ; n < SYM ; n++)
        {
          float xr = 0, xi = 0;
          int idx = base + n;
          if(idx >= 0 && idx < WIN) { xr = x[idx].i; xi = x[idx].q; }
          float yr = xr * zr - xi * zi, yi = xr * zi + xi * zr;
          a0r += yr; a0i += yi;
          a1r += yr * tc[1][n] + yi * ts[1][n]; a1i += yi * tc[1][n] - yr * ts[1][n];
          a2r += yr * tc[2][n] + yi * ts[2][n]; a2i += yi * tc[2][n] - yr * ts[2][n];
          a3r += yr * tc[3][n] + yi * ts[3][n]; a3i += yi * tc[3][n] - yr * ts[3][n];
          // Advance the rotator
          float nr = zr * wr - zi * wi, ni = zr * wi + zi * wr;
          zr = nr; zi = ni;
          float nwr = wr * ur - wi * ui, nwi = wr * ui + wi * ur;
          wr = nwr; wi = nwi;
        }
        // Keep the rotators on the unit circle
        float mz = 1.0f / sqrtf(zr * zr + zi * zi); zr *= mz; zi *= mz;
        float mw = 1.0f / sqrtf(wr * wr + wi * wi); wr *= mw; wi *= mw;
        p[i][0] = a0r * a0r + a0i * a0i;
        p[i][1] = a1r * a1r + a1i * a1i;
        p[i][2] = a2r * a2r + a2i * a2i;
        p[i][3] = a3r * a3r + a3i * a3i;
      }
    }

    static float syncScore(float p[NSYM][4])
    {
      float acc = 0;
      for(int i = 0 ; i < NSYM ; i++)
      {
        float d = (p[i][1] + p[i][3]) - (p[i][0] + p[i][2]);
        acc += SW.w[i] * d;
      }
      return(acc);
    }

    bool tryCandidate(const Cand &cd, Spot &sp, int fanoCycles, Track *tk)
    {
      float (*p)[4] = pb;
      int s0 = cd.s0;
      float f0 = cd.b * DF;
      float dr = (float)cd.drift;
      tonePowers(s0, f0, dr, p);
      float best = syncScore(p);

      // Hill climb: start, frequency, drift
      static const int   dss[] = { -32, 32, -16, 16, -8, 8, -4, 4 };
      static const float dfs[] = { -0.5f, 0.5f, -0.25f, 0.25f, -0.12f, 0.12f };
      static const float dds[] = { -1.0f, 1.0f, -0.5f, 0.5f };
      for(int round = 0 ; round < fineRounds ; round++)
      {
        for(int k = 0 ; k < 8 ; k++)
        {
          tonePowers(s0 + dss[k], f0, dr, p);
          float v = syncScore(p);
          if(v > best) { best = v; s0 += dss[k]; }
        }
        for(int k = 0 ; k < 6 ; k++)
        {
          tonePowers(s0, f0 + dfs[k], dr, p);
          float v = syncScore(p);
          if(v > best) { best = v; f0 += dfs[k]; }
        }
        for(int k = 0 ; k < 4 ; k++)
        {
          tonePowers(s0, f0, dr + dds[k], p);
          float v = syncScore(p);
          if(v > best) { best = v; dr += dds[k]; }
        }
      }
      tonePowers(s0, f0, dr, p);

      // Soft decisions for the data bit of each symbol: amplitude of the
      // tone it would be if the bit were 1 minus the one if 0
      float soft[NSYM], mean = 0, var = 0;
      for(int i = 0 ; i < NSYM ; i++)
      {
        int t0 = SYNC[i], t1 = SYNC[i] + 2;
        soft[i] = sqrtf(p[i][t1]) - sqrtf(p[i][t0]);
        mean += fabsf(soft[i]);
      }
      mean /= NSYM;
      if(mean <= 0) return(false);
      for(int i = 0 ; i < NSYM ; i++) { float v = soft[i] / mean; var += v * v; }
      float scale = 36.0f / sqrtf(var / NSYM);        // About 1 sigma -> +-36 of +-127
      // De-interleave into the order the encoder made the bits
      uint8_t sym[NSYM];
      int pidx = 0;
      for(int i = 0 ; i < 256 ; i++)
      {
        int j = bitrev8(i);
        if(j < NSYM)
        {
          float v = soft[j] / mean * scale + 128.0f;
          sym[pidx++] = (uint8_t)(v < 1 ? 1 : v > 255 ? 255 : v);
        }
      }

      uint8_t bits[NBITS];
#ifdef WSPR_COUNT
      fanoRuns++;
#endif
      bool fok = fano(sym, bits, fanoCycles);
#ifdef WSPR_DEBUG
      printf("   cand z %.1f s0 %d b %d dr %d -> s0 %d f0 %.2f dr %.1f sync %.3g fano %d\n", cd.score, cd.s0, cd.b, cd.drift, s0, f0, dr, best, fok);
#endif
      if(!fok) return(false);
      char call[7], grid[5];
      int dbm;
      if(!unpack(bits, call, grid, &dbm)) return(false);

      // SNR from the tones the message says were sent
      uint8_t tones[NSYM];
      encode(bits, tones);
      float sig = 0;
      for(int i = 0 ; i < NSYM ; i++) sig += p[i][tones[i]];
      sig /= NSYM;
      // Noise: the median levels of bins just outside the signal (inside it,
      // a strong signal leaks into its own bins); the lower side of the two,
      // so that a neighbouring station does not count as noise. Taken as the
      // mean power of an unwindowed 256 point DFT.
      int lo = (int)floorf((f0 - fabsf(dr) * 0.5f) / DF) + 72, hi = (int)ceilf((f0 + 3 * DF + fabsf(dr) * 0.5f) / DF) + 72;
      float sideL = 0, sideR = 0; int nL = 0, nR = 0;
      for(int k = lo - 6 ; k <= lo - 3 ; k++) if(k >= 0 && k < Work::BINS) { sideL += nz[k]; nL++; }
      for(int k = hi + 3 ; k <= hi + 6 ; k++) if(k >= 0 && k < Work::BINS) { sideR += nz[k]; nR++; }
      float noise = 1.0f;
      if(nL && nR) noise = fminf(sideL / nL, sideR / nR);
      else if(nL) noise = sideL / nL;
      else if(nR) noise = sideR / nR;
      noise *= (256.0f / 96.0f) / 0.6931f;               // Hann -> unwindowed, median -> mean
      float ratio = (sig - noise) / noise;
      float snr = ratio > 0.001f ? 10 * log10f(ratio) - 32.3f : -33.0f;

      tk->s0 = s0; tk->f0 = f0; tk->dr = dr; memcpy(tk->tones, tones, NSYM);
      strcpy(sp.call, call); strcpy(sp.grid, grid);
      sp.dbm = (int8_t)dbm;
      sp.snr = (int16_t)lroundf(snr);
      sp.dt = (s0 - NOMINAL) / (float)FS;
      sp.freq = 1500.0f + f0 + 1.5f * DF;
      sp.drift = (int8_t)lroundf(dr);
      return(true);
    }

    //
    // Fano sequential decoder for the K = 32, rate 1/2 code. sym: 162 soft
    // values 1..255 (128 = unknown, high = the coded bit is 1), in encoder
    // order. Returns the 81 decoded bits.
    //
    static int metric(int bit, int y)
    {
      // log2 of p(y | bit) / p(y) minus the rate, for a logistic likelihood
      float l = (y - 128) * (1.0f / 24.0f);               // Log likelihood ratio, about
      float pr = 1.0f / (1.0f + expf(bit ? -l : l));       // p(bit | y) with equal priors
      return((int)lroundf(10.0f * (log2f(2.0f * pr) - 0.5f)));
    }

    struct Node { uint32_t reg; int gamma; int m[2]; int bitOf[2]; int i; };
    Node nodeBuf[NBITS + 1];

    bool fano(const uint8_t *sym, uint8_t *data, int maxCycles)
    {
      Node *nodes = nodeBuf;
      const int delta = 17;

      auto setup = [&](int d)
      {
        Node &n = nodes[d];
        int nb = d < 50 ? 2 : 1;                            // The tail is zeros
        int mm[2];
        for(int b = 0 ; b < nb ; b++)
        {
          uint32_t r = (n.reg << 1) | b;
          mm[b] = mt[parity32(r & POLY1)][sym[2 * d]] + mt[parity32(r & POLY2)][sym[2 * d + 1]];
        }
        if(nb == 1) { n.m[0] = mm[0]; n.bitOf[0] = 0; n.m[1] = -1000000; n.bitOf[1] = 0; }
        else if(mm[0] >= mm[1]) { n.m[0] = mm[0]; n.bitOf[0] = 0; n.m[1] = mm[1]; n.bitOf[1] = 1; }
        else { n.m[0] = mm[1]; n.bitOf[0] = 1; n.m[1] = mm[0]; n.bitOf[1] = 0; }
        n.i = 0;
      };

      int d = 0, t = 0;
      nodes[0].reg = 0; nodes[0].gamma = 0;
      setup(0);
      for(int cycles = 0 ; cycles < maxCycles ; cycles++)
      {
        Node &n = nodes[d];
        int ng = n.gamma + n.m[n.i];
        if(ng >= t)
        {
          if(n.gamma < t + delta) while(ng >= t + delta) t += delta;     // Tighten on a first visit
          nodes[d + 1].gamma = ng;
          nodes[d + 1].reg = (n.reg << 1) | n.bitOf[n.i];
          d++;
          if(d == NBITS)
          {
            for(int k = 0 ; k < NBITS ; k++) data[k] = nodes[k + 1].reg & 1;
            return(true);
          }
          setup(d);
          continue;
        }
        // Look backward
        for(;;)
        {
          if(d == 0 || nodes[d - 1].gamma < t)
          {
            t -= delta;
            if(nodes[d].i != 0) nodes[d].i = 0;
            break;
          }
          d--;
          if(nodes[d].i == 0 && nodes[d].m[1] > -1000000) { nodes[d].i = 1; break; }
        }
      }
      return(false);
    }
  };
}

#endif // WSPRRX_H
