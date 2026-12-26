#include "/home/claude/resonik-ats-mini/ats-mini/PskReporter.h"
#include <stdio.h>
static int fails = 0;
static void chk(const char *msg, bool exp, const char *expCall, const char *expGrid)
{
  char call[PSK_CALL_MAX+1] = "?", grid[5] = "?";
  bool ok = pskSender(msg, call, grid);
  bool pass = ok == exp && (!exp || (!strcmp(call, expCall) && !strcmp(grid, expGrid)));
  printf("%s  %-34s -> %s %s %s\n", pass ? "ok  " : "FAIL", msg, ok ? "spot" : "skip", ok ? call : "", ok ? grid : "");
  if(!pass) fails++;
}
int main()
{
  chk("CQ EP2MHB LL58",            true,  "EP2MHB", "LL58");
  chk("CQ DX K1ABC FN42",          true,  "K1ABC",  "FN42");
  chk("CQ NA W9XYZ EN52",          true,  "W9XYZ",  "EN52");
  chk("CQ POTA K4ABC EM73",        true,  "K4ABC",  "EM73");
  chk("CQ 123 DL1ABC JO62",        true,  "DL1ABC", "JO62");
  chk("CQ VK3ABC/P QF22",          true,  "VK3ABC/P","QF22");
  chk("CQ K1ABC",                  true,  "K1ABC",  "");
  chk("K1ABC W9XYZ EN52",          true,  "W9XYZ",  "EN52");   // first reply carries the sender's grid
  chk("K1ABC W9XYZ -10",           true,  "W9XYZ",  "");
  chk("K1ABC W9XYZ R-10",          true,  "W9XYZ",  "");
  chk("K1ABC W9XYZ RRR",           true,  "W9XYZ",  "");
  chk("K1ABC W9XYZ RR73",          true,  "W9XYZ",  "");       // RR73 is not a locator
  chk("K1ABC W9XYZ 73",            true,  "W9XYZ",  "");
  chk("<K1ABC> W9XYZ -05",         true,  "W9XYZ",  "");       // addressee hashed, sender known
  chk("K1ABC <W9XYZ> -05",         false, "", "");            // sender hashed: unknown
  chk("<...> W9XYZ R-08",          true,  "W9XYZ",  "");
  chk("K1ABC <...> -05",           false, "", "");
  chk("K1ABC RR73; W9XYZ <KH1/KH7Z> -08", false, "", "");     // DXpedition fox message
  chk("TNX BOB 73 GL",             false, "", "");            // free text
  chk("73 K1ABC",                  false, "", "");
  chk("QRP K1ABC",                 false, "", "");
  chk("CQ TEST",                   false, "", "");
  chk("CQ DX",                     false, "", "");
  chk("CQ",                        false, "", "");
  chk("",                          false, "", "");
  chk("123456789ABCDEF012",        false, "", "");            // telemetry
  chk("cq k1abc fn42",             true,  "K1ABC",  "FN42");   // case does not matter
  chk("CQ ABCDEFGHIJKLMNOPQRST FN42", false, "", "");         // absurd token
  // contest style, extra words are ignored
  chk("K1ABC W9XYZ R 6A EMA",      true,  "W9XYZ",  "");
  // callsign validity
  printf("valid: %d %d %d %d %d %d\n", pskCallValid("EP2MHB"), pskCallValid("VK3ABC/P"), pskCallValid("A1"), pskCallValid("ABCDEF"), pskCallValid("/K1ABC"), pskCallValid("ep2mhb"));
  if(!(pskCallValid("EP2MHB") && pskCallValid("VK3ABC/P") && !pskCallValid("A1") && !pskCallValid("ABCDEF") && !pskCallValid("/K1ABC") && !pskCallValid("ep2mhb"))) { puts("FAIL callValid"); fails++; }

  // De-duplication: one hour per station and channel
  PskSeen tab[4]; memset(tab, 0, sizeof tab);
  uint32_t a = pskKey("K1ABC", 4), b = pskKey("K1ABC", 5), c = pskKey("W9XYZ", 4);
  bool r1 = pskSeenBefore(tab, 4, a, 1000);   // new
  bool r2 = pskSeenBefore(tab, 4, a, 1015);   // repeat
  bool r3 = pskSeenBefore(tab, 4, b, 1030);   // other channel: new
  bool r4 = pskSeenBefore(tab, 4, c, 1045);   // other station: new
  bool r5 = pskSeenBefore(tab, 4, a, 1000 + 3599); // still within the hour
  bool r6 = pskSeenBefore(tab, 4, a, 1000 + 3600); // hour is up: reported again
  bool r7 = pskSeenBefore(tab, 4, a, 1000 + 3601); // and then quiet for another hour
  printf("dedupe: %d %d %d %d %d %d %d (expect 0 1 0 0 1 0 1)\n", r1, r2, r3, r4, r5, r6, r7);
  if(!(!r1 && r2 && !r3 && !r4 && r5 && !r6 && r7)) { puts("FAIL dedupe"); fails++; }
  // Full table: oldest entry is replaced, no crash, newest stays
  for(uint32_t i = 0; i < 50; i++) pskSeenBefore(tab, 4, pskKey("X1A", (uint8_t)i), 5000 + i);
  bool recent = pskSeenBefore(tab, 4, pskKey("X1A", 49), 5100);
  printf("table full, newest remembered: %d (expect 1)\n", recent);
  if(!recent) { puts("FAIL evict"); fails++; }
  printf("%s (%d failures)\n", fails ? "FAILED" : "ALL PASSED", fails);
  return fails != 0;
}
