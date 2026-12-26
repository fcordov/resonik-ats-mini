#include "/home/claude/resonik-ats-mini/ats-mini/WsprRx.h"
#include <stdio.h>
#include <vector>
#include <random>
#include <string>
#include <chrono>
using namespace Wspr;
static std::mt19937 rng(12345);
static float gauss() { static std::normal_distribution<float> n(0,1); return n(rng); }

// Synthetic baseband window: messages with their own snr(dB in 2500), tone-0 offset (Hz from 1500), dt (s), drift (Hz)
struct Sig { const char *call, *grid; int dbm; float snr, f0, dt, drift; };
static void synth(std::vector<Cplx16> &bb, const std::vector<Sig> &sigs, float noiseSigma)
{
  std::vector<float> re(WIN), im(WIN);
  for(int i = 0; i < WIN; i++) { re[i] = noiseSigma * gauss() * 0.70710678f; im[i] = noiseSigma * gauss() * 0.70710678f; }
  for(const Sig &s : sigs)
  {
    uint8_t bits[NBITS], tones[NSYM];
    if(!pack(s.call, s.grid, s.dbm, bits)) { printf("pack fail %s\n", s.call); continue; }
    encode(bits, tones);
    float A = sqrtf(powf(10.0f, s.snr / 10.0f) * noiseSigma * noiseSigma * (2500.0f / 375.0f));
    int start = NOMINAL + (int)lroundf(s.dt * FS);
    double ph = 0;
    for(int n = 0; n < SPAN; n++)
    {
      int sym = n / SYM;
      float t = n / (float)FS;
      float f = s.f0 + tones[sym] * DF + s.drift * (t / (SPAN / (float)FS) - 0.5f);
      ph += 2 * M_PI * f / FS;
      int idx = start + n;
      if(idx >= 0 && idx < WIN) { re[idx] += A * cos(ph); im[idx] += A * sin(ph); }
    }
  }
  bb.resize(WIN);
  for(int i = 0; i < WIN; i++) { bb[i].i = (int16_t)lroundf(re[i]); bb[i].q = (int16_t)lroundf(im[i]); }
}

int main(int argc, char **argv)
{
  Decoder *dec = new Decoder(); if(getenv("FINE")) dec->fineRounds = atoi(getenv("FINE"));
  Work *w = new Work();
  std::string mode = argc > 1 ? argv[1] : "synth";
  if(mode == "synth")
  {
    // One signal at a time at a range of SNRs; count decodes
    float snrs[] = { -10, -20, -24, -26, -27, -28, -29, -30 };
    int trials = argc > 2 ? atoi(argv[2]) : 6;
    for(float snr : snrs)
    {
      int ok = 0, snrErrSum = 0;
      for(int t = 0; t < trials; t++)
      {
        float f0 = -60 + 120.0f * (rng() % 1000) / 1000.0f;
        float dt = -1.5f + 3.0f * (rng() % 1000) / 1000.0f;
        float dr = -2 + 4.0f * (rng() % 1000) / 1000.0f;
        std::vector<Sig> sigs = { { "K1ABC", "FN42", 33, snr, f0, dt, dr } };
        std::vector<Cplx16> bb; synth(bb, sigs, 2000.0f);
        Spot out[8];
        int n = dec->decode(bb.data(), w, out, 8);
        for(int k = 0; k < n; k++) if(!strcmp(out[k].call, "K1ABC") && !strcmp(out[k].grid, "FN42") && out[k].dbm == 33) { ok++; snrErrSum += out[k].snr - (int)lroundf(snr); }
        if(n && (strcmp(out[0].call, "K1ABC") || out[0].dbm != 33)) printf("  WRONG decode at %.0f dB: %s %s %d\n", snr, out[0].call, out[0].grid, out[0].dbm);
      }
      printf("snr %4.0f dB: %d/%d decoded, mean SNR error %.1f dB\n", snr, ok, trials, ok ? (float)snrErrSum / ok : 0.0f);
    }
  }
  else if(mode == "noise")
  {
    int windows = argc > 2 ? atoi(argv[2]) : 20, bad = 0;
    for(int t = 0; t < windows; t++)
    {
      std::vector<Cplx16> bb; synth(bb, {}, 2000.0f);
      Spot out[8];
      int n = dec->decode(bb.data(), w, out, 8);
      for(int k = 0; k < n; k++) { printf("  FALSE decode: %s %s %d snr %d\n", out[k].call, out[k].grid, out[k].dbm, out[k].snr); bad++; }
    }
    printf("noise only: %d windows, %d false decodes\n", windows, bad);
  }
  else if(mode == "multi")
  {
    std::vector<Sig> sigs = {
      { "K1ABC", "FN42", 33, -12, -50, 0.2f, 0 }, { "EP2MHB", "LL58", 23, -18, -20, -0.5f, 1 },
      { "W9XYZ", "EN52", 37, -22, 10, 0.9f, -1 }, { "DL1ABC", "JO62", 30, -25, 40, 0.1f, 0 }, { "VK3ABC", "QF22", 20, -26, 70, 1.2f, 2 } };
    std::vector<Cplx16> bb; synth(bb, sigs, 2000.0f);
    Spot out[16];
    auto t0 = std::chrono::steady_clock::now();
    int n = dec->decode(bb.data(), w, out, 16);
    double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    for(int k = 0; k < n; k++) printf("  %-7s %s %2d  snr %3d dt %5.2f f %7.2f drift %d\n", out[k].call, out[k].grid, out[k].dbm, out[k].snr, out[k].dt, out[k].freq, out[k].drift);
    printf("%d of %zu decoded in %.0f ms (PC)\n", n, sigs.size(), ms);
  }
  else if(mode == "bbfile")
  {
    std::vector<Cplx16> bb(WIN); FILE *f = fopen(argv[2], "rb"); if(fread(bb.data(), 4, WIN, f) != (size_t)WIN) puts("short"); fclose(f);
    int cyc = getenv("FANO") ? atoi(getenv("FANO")) : 60000;
    Spot out[16]; int cnt = dec->decode(bb.data(), w, out, 16, 80, cyc);
    for(int k = 0; k < cnt; k++) printf("  snr %3d dt %5.2f f %9.2f  %-7s %s %2d  drift %d\n", out[k].snr, out[k].dt, out[k].freq, out[k].call, out[k].grid, out[k].dbm, out[k].drift);
    printf("%d decoded\n", cnt);
  }
  else if(mode == "wav")
  {
    // 12 kHz or 6 kHz mono 16-bit WAV that starts at the even minute
    FILE *f = fopen(argv[2], "rb"); if(!f) { puts("no file"); return 1; }
    uint8_t hdr[44]; fread(hdr, 1, 44, f);
    int fs = hdr[24] | hdr[25] << 8 | hdr[26] << 16;
    std::vector<int16_t> a; int16_t buf[4096]; size_t r;
    while((r = fread(buf, 2, 4096, f)) > 0) a.insert(a.end(), buf, buf + r);
    fclose(f);
    int skip = argc > 3 ? atoi(argv[3]) : 0;
    FrontEnd *fe = new FrontEnd(); fe->init(fs);
    std::vector<int16_t> in(fs, 0);                       // 1 s before the minute
    in.insert(in.end(), a.begin() + skip, a.end());
    std::vector<Cplx16> bb(WIN + 1000, Cplx16{0,0});
    int n = fe->feed(in.data(), (int)in.size(), bb.data(), WIN);
    printf("fs %d: %zu samples -> %d baseband samples\n", fs, a.size(), n);
    Spot out[16];
    auto t0 = std::chrono::steady_clock::now();
    int cyc = getenv("FANO") ? atoi(getenv("FANO")) : 60000; int cnt = dec->decode(bb.data(), w, out, 16, 80, cyc);
    double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    for(int k = 0; k < cnt; k++) printf("  snr %3d dt %5.2f f %9.2f  %-7s %s %2d  drift %d\n", out[k].snr, out[k].dt, out[k].freq, out[k].call, out[k].grid, out[k].dbm, out[k].drift);
    printf("%d decoded in %.0f ms (PC), %ld fine-tune trials, %ld Fano runs\n", cnt, ms, dec->trials, dec->fanoRuns);
  }
  return 0;
}
