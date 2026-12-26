#include "/home/claude/resonik-ats-mini/ats-mini/WsprNet.h"
int main()
{
  // 2015-04-26 09:18 UTC window (the sample recording), 20 m dial 14.0956
  struct tm tm = {}; tm.tm_year = 115; tm.tm_mon = 3; tm.tm_mday = 26; tm.tm_hour = 9; tm.tm_min = 18;
  time_t t = timegm(&tm);
  WsprSpot s = {}; strcpy(s.call, "ND6P"); strcpy(s.grid, "DM04"); s.dbm = 30; s.drift = 0; s.snr = -9; s.dt = 11; s.hz = 14095600 + 1446; s.t = t;
  char b[400];
  size_t n = wsprNetBody(b, sizeof(b), s, "EP2MHB", "LL58qd", 14095600, "RESONIK-2.48-r11");
  printf("%zu: %s\n", n, b);
  s.dt = -8; s.snr = -21; s.drift = -1; strcpy(s.call, "NM7J");
  n = wsprNetBody(b, sizeof(b), s, "EP2MHB", "LL58", 14095600, "RESONIK-2.48-r11");
  printf("%zu: %s\n", n, b);
  char tiny[40]; printf("too small -> %zu\n", wsprNetBody(tiny, sizeof(tiny), s, "EP2MHB", "LL58", 14095600, "v"));
}
