#include "math.h"
#include "Common.h"
#include "Diag.h"
#include "Themes.h"
#include "Utils.h"
#include "Draw.h"
#include "EIBI.h"
#include "Ota.h"
#include "BleMode.h"
#include "Menu.h"
#include "Memories.h"
#include "BandPlan.h"
#include "Resonik.h"
#include "TileMenuData.h"
#include "CwAudio.h"
#include "Ft8.h"
#include "Patches.h"
#include "Storage.h"
#include "WifiSetup.h"
#include "UpdateNotice.h"
#include "FreqPad.h"
#include "Locator.h"
#include "PskReporter.h"
#include "WsprNet.h"
#include "OnAir.h"
#include "DigiPage.h"
#include "BandView.h"

#include <time.h>

//
// Bands Menu
//
// TO CONFIGURE YOUR OWN BAND PLAN:
// Add new bands by inserting new lines in the table below. Remove
// bands by deleting lines. Change bands by editing lines below.
//
// NOTE:
// You have to RESET PREFERENCES after adding or removing lines in this
// table. Turn your receiver on with the encoder push button pressed
// at first time to RESET the preferences.
//

int bandIdx = 0;

// All band frequencies are in Hz.
// Band limits are expanded to align with the nearest tuning scale mark
// Do not forget to update the bands table in the manual.md
Band bands[] =
{
  {"VHF",  FM_BAND_TYPE, FM, FM,  64000000, 108000000, 103900000, 2, 0, 0, 0},
  // All band. LW, MW and SW (from 150kHz to 30MHz)
  {"ALL",  SW_BAND_TYPE, AM, AM,    150000,  30000000,  15000000, 1, 4, 0, 0},
  {"11M",  SW_BAND_TYPE, AM, AM,  25600000,  26100000,  25850000, 1, 4, 0, 0},
  {"13M",  SW_BAND_TYPE, AM, AM,  21500000,  21900000,  21650000, 1, 4, 0, 0},
  {"15M",  SW_BAND_TYPE, AM, AM,  18900000,  19100000,  18950000, 1, 4, 0, 0},
  {"16M",  SW_BAND_TYPE, AM, AM,  17400000,  18100000,  17650000, 1, 4, 0, 0},
  {"19M",  SW_BAND_TYPE, AM, AM,  15100000,  15900000,  15450000, 1, 4, 0, 0},
  {"22M",  SW_BAND_TYPE, AM, AM,  13500000,  13900000,  13650000, 1, 4, 0, 0},
  {"25M",  SW_BAND_TYPE, AM, AM,  11000000,  13000000,  11850000, 1, 4, 0, 0},
  {"31M",  SW_BAND_TYPE, AM, AM,   9000000,  11000000,   9650000, 1, 4, 0, 0},
  {"41M",  SW_BAND_TYPE, AM, AM,   7000000,   9000000,   7300000, 1, 4, 0, 0},
  {"49M",  SW_BAND_TYPE, AM, AM,   5000000,   7000000,   6000000, 1, 4, 0, 0},
  {"60M",  SW_BAND_TYPE, AM, AM,   4000000,   5100000,   4950000, 1, 4, 0, 0},
  {"75M",  SW_BAND_TYPE, AM, AM,   3500000,   4000000,   3950000, 1, 4, 0, 0},
  {"90M",  SW_BAND_TYPE, AM, AM,   3000000,   3500000,   3300000, 1, 4, 0, 0},
//  {"25M",  SW_BAND_TYPE, AM, AM,  11600000,  12100000,  11850000, 1, 4, 0},
//  {"31M",  SW_BAND_TYPE, AM, AM,   9400000,   9900000,   9650000, 1, 4, 0},
//  {"41M",  SW_BAND_TYPE, AM, AM,   7200000,   7500000,   7300000, 1, 4, 0},
//  {"49M",  SW_BAND_TYPE, AM, AM,   5900000,   6200000,   6000000, 1, 4, 0},
//  {"60M",  SW_BAND_TYPE, AM, AM,   4700000,   5100000,   4950000, 1, 4, 0},
//  {"75M",  SW_BAND_TYPE, AM, AM,   3900000,   4000000,   3950000, 1, 4, 0},
//  {"90M",  SW_BAND_TYPE, AM, AM,   3200000,   3400000,   3300000, 1, 4, 0},
  {"MW3",  MW_BAND_TYPE, AM, AM,   1700000,   3500000,   2500000, 1, 4, 0, 0},
  {"MW2",  MW_BAND_TYPE, AM, AM,    495000,   1701000,    783000, 2, 4, 0, 0},
  {"MW1",  MW_BAND_TYPE, AM, AM,    150000,   1800000,    810000, 3, 4, 0, 0},
  {"160M", MW_BAND_TYPE, LSB, LSB,   1800000,   2000000,   1900000, 5, 4, 0, 0},
  {"80M",  SW_BAND_TYPE, LSB, LSB,   3500000,   4000000,   3800000, 5, 4, 0, 0},
  {"40M",  SW_BAND_TYPE, LSB, LSB,   7000000,   7300000,   7150000, 5, 4, 0, 0},
  {"30M",  SW_BAND_TYPE, LSB, LSB,  10000000,  10200000,  10125000, 5, 4, 0, 0},
  {"20M",  SW_BAND_TYPE, USB, USB,  14000000,  14400000,  14100000, 5, 4, 0, 0},
  {"17M",  SW_BAND_TYPE, USB, USB,  18000000,  18200000,  18115000, 5, 4, 0, 0},
  {"15M",  SW_BAND_TYPE, USB, USB,  21000000,  21500000,  21225000, 5, 4, 0, 0},
  {"12M",  SW_BAND_TYPE, USB, USB,  24800000,  25000000,  24940000, 5, 4, 0, 0},
  {"10M",  SW_BAND_TYPE, USB, USB,  28000000,  29700000,  28500000, 5, 4, 0, 0},
  // https://www.hfunderground.com/wiki/CB
  // Also see MIN_CB_FREQUENCY and MAX_CB_FREQUENCY
  {"CB",   SW_BAND_TYPE, AM, AM,  25000000,  28000000,  27135000, 0, 4, 0, 0},
};

int getTotalBands() { return(ITEM_COUNT(bands)); }
Band *getCurrentBand() { return(&bands[bandIdx]); }

static int findBand(uint32_t freq, uint8_t mode, int preferredBand, int8_t preferredMode)
{
  if(preferredBand >= 0 && preferredBand < getTotalBands() &&
     (preferredMode < 0 || bands[preferredBand].defaultMode == preferredMode) &&
     isFreqInBand(&bands[preferredBand], freq)) return preferredBand;

  int best = -1;
  uint32_t bestWidth = UINT32_MAX;
  // ALL is wider than every overlapping named band, so it is the fallback.
  for(int i = 0; i < getTotalBands(); i++)
  {
    const Band &band = bands[i];
    if(preferredMode >= 0 && band.defaultMode != preferredMode) continue;
    if(!isFreqInBand(&band, freq)) continue;
    const uint32_t width = band.maximumFreq - band.minimumFreq;
    // Equal widths prefer the default mode; otherwise keep table order.
    if(best < 0 || width < bestWidth ||
       (width == bestWidth && band.defaultMode == mode && bands[best].defaultMode != mode))
    {
      best = i;
      bestWidth = width;
    }
  }
  return best;
}

//
// Main Menu
//

#define MENU_MODE         0
#define MENU_BAND         1
#define MENU_VOLUME       2
#define MENU_VFO          3
#define MENU_STEP         4
#define MENU_SEEK         5
#define MENU_SCAN         6
#define MENU_MEMORY       7
#define MENU_SQUELCH      8
#define MENU_BW           9
#define MENU_AGC_ATT     10
#define MENU_AVC         11
#define MENU_SOFTMUTE    12
#define MENU_BEACONS     13  // RESONIK
#define MENU_MEMSCAN     14  // RESONIK
#define MENU_SCANNER     15  // RESONIK R3
#define MENU_FREQPAD     16  // RESONIK R5
#define MENU_BANDVIEW    17  // RESONIK R5
#define MENU_AUTOSTORE   18  // RESONIK R5
#define MENU_ONAIR       19  // RESONIK R6
#define MENU_SETTINGS    20

int8_t menuIdx = MENU_VOLUME;

static const char *menu[] =
{
  "Mode",
  "Band",
  "Volume",
  "VFO A/B",
  "Step",
  "Seek",
  "Scan",
  "Memory",
  "Squelch",
  "Bandwidth",
  "AGC/ATTN",
  "AVC",
  "SoftMute",
  "Beacons",
  "Mem Scan",
  "Auto Scan",
  "Freq Entry",
  "Band View",
  "Auto-Store",
  "EiBi",          // R8: the EiBi page (On Air, Full schedule, search, settings)
  "Settings",
};

//
// Settings Menu
//

#define MENU_BRIGHTNESS   0
#define MENU_DATETIME     1
#define MENU_UTCOFFSET    2
#define MENU_SLEEP        3
#define MENU_SLEEPMODE    4
#define MENU_OFFTIMER     5
#define MENU_THEME        6
#define MENU_UI           7
#define MENU_ZOOM         8
#define MENU_SCROLL       9
#define MENU_ENC_ACCEL    10
#define MENU_RDS          11
#define MENU_FM_STEREO    12
#define MENU_FM_REGION    13
#define MENU_ANTCAP       14
#define MENU_CALIBRATION  15
#define MENU_DSP_PATCHES  16
#define MENU_LOADEIBI     17
#define MENU_UPDATEFW     18
#define MENU_USBMODE      19
#define MENU_TCPMODE      20
#define MENU_BLEMODE      21
#define MENU_WIFIMODE     22
#define MENU_BANDPLAN     23  // RESONIK
#define MENU_AUTOATT      24  // RESONIK
#define MENU_MENUSTYLE    25  // RESONIK
#define MENU_LOGGER       26  // RESONIK
#define MENU_PROPAG       27  // RESONIK
#define MENU_KNOB         28  // RESONIK
#define MENU_CWDEC        29  // RESONIK R3
#define MENU_CWSTRIP      30  // RESONIK R3
#define MENU_BPAREA       31  // RESONIK R3
#define MENU_FT8          32  // RESONIK R3
#define MENU_FREQLOCK     33  // RESONIK R3
#define MENU_PERF         34  // RESONIK R3
#define MENU_UPDNOTICE    35  // RESONIK R5
#define MENU_BATTDISP     36  // RESONIK R5
#define MENU_DIGI         37  // RESONIK R5
#define MENU_DECAUDIO     38  // RESONIK R5
#define MENU_BLEPOWER     39  // RESONIK R5
#define MENU_QTH          40  // RESONIK R6
#define MENU_AMP_CLASS    41  // Upstream v2.48
#define MENU_FT8HOP       42  // RESONIK R6
#define MENU_PSKREP       43  // RESONIK R10
#define MENU_CALLSIGN     44  // RESONIK R10
#define MENU_WSPR         45  // RESONIK R11
#define MENU_WSPRNET      46  // RESONIK R11
#define MENU_ABOUT        47
// RESONIK R4: Wi-Fi mode, Wi-Fi Power and joining a network are one item,
// "Wi-Fi" (MENU_WIFIMODE), which opens the Wi-Fi page (WifiSetup.cpp)


static const char *const ampClassDesc[] = { "AB", "D" };   // Upstream v2.48
static const char *const ft8HopDesc[] = { "Off", "On" };     // R6

static uint8_t updateFwIdx = 0;
static const char *const updateFwActions[] = {"Check", "Update"};

int8_t settingsIdx = MENU_BRIGHTNESS;

static const char *settings[] =
{
  "Brightness",
  "Date/Time",
  "Time Zone",
  "Sleep Timer",
  "Sleep Mode",
  "Off Timer",
  "Theme",
  "UI Layout",
  "Zoom Menu",
  "Scroll Dir.",
  "Enc. Accel.",
  "RDS",
  "FM Stereo",
  "FM Region",
  "Capacitor",
  "Calibration",
  "DSP Patches",
  "Load EiBi",
  "Update FW",
  "USB Port",
  "TCP Port",
  "Bluetooth",
  "Wi-Fi",
  "Band Plan",
  "Auto Att.",
  "Menu Style",
  "Logger",
  "Propagation",
  "Knob",
  "CW Decoder",
  "CW Strip",
  "Plan Area",
  "FT8/FT4",
  "Freq Lock",
  "CPU",
  "Upd. Notice",
  "Battery",
  "Digital",
  "Dec. Audio",
  "BT Power",
  "Locator",
  "Amp Class",
  "FT8 Hop",
  "PSK Report",
  "Callsign",
  "WSPR",
  "WSPRnet",
  "About",
};

//
// Tile menu (RESONIK): six categories, each a page of tiles behind a Back
// tile. Items point into menu[] or, with TILE_SET, into settings[], so the
// labels and actions are shared with the classic menu. Everyday items come
// first, the rest A to Z.
//
#define TILE_SET  0x80

typedef struct
{
  TileIcon icon;
  uint8_t  id;
} TileEntry;

typedef struct
{
  const char *label;
  TileIcon icon;
  const TileEntry *items;
  uint8_t count;
} TileCategory;

static const TileEntry tileTuning[] =
{
  { TI_BAND, MENU_BAND }, { TI_MODE, MENU_MODE }, { TI_BANDWIDTH, MENU_BW },
  { TI_LOCK, TILE_SET | MENU_FREQLOCK },
  { TI_REGION, TILE_SET | MENU_FM_REGION }, { TI_RDS, TILE_SET | MENU_RDS },
  { TI_SCAN, MENU_SCAN }, { TI_SCANNER, MENU_SCANNER }, { TI_SEEK, MENU_SEEK }, { TI_STEP, MENU_STEP }, { TI_VFO, MENU_VFO },
  { TI_DIAL, MENU_FREQPAD }, { TI_FT8, MENU_BANDVIEW },
  { TI_CAP, TILE_SET | MENU_ANTCAP },
};
static const TileEntry tileAudio[] =
{
  { TI_VOLUME, MENU_VOLUME }, { TI_AGC, MENU_AGC_ATT }, { TI_ATT, TILE_SET | MENU_AUTOATT },
  { TI_AVC, MENU_AVC }, { TI_STEREO, TILE_SET | MENU_FM_STEREO },
  { TI_SOFTMUTE, MENU_SOFTMUTE }, { TI_SQUELCH, MENU_SQUELCH },
  { TI_VOLUME, TILE_SET | MENU_AMP_CLASS },
};
static const TileEntry tileMemory[] =
{
  { TI_MEMORY, MENU_MEMORY }, { TI_LOG, TILE_SET | MENU_LOGGER }, { TI_MEMSCAN, MENU_MEMSCAN },
  { TI_DOWNLOAD, MENU_AUTOSTORE },
};
static const TileEntry tileHam[] =
{
  // RESONIK R11: the digital modes first, in the order they are set up
  { TI_HAM, TILE_SET | MENU_CALLSIGN }, { TI_GLOBE, TILE_SET | MENU_QTH },
  { TI_FT8, TILE_SET | MENU_FT8 }, { TI_FT8, TILE_SET | MENU_WSPR },
  { TI_NETWORK, TILE_SET | MENU_PSKREP }, { TI_NETWORK, TILE_SET | MENU_WSPRNET },
  { TI_BANDPLAN, TILE_SET | MENU_BANDPLAN }, { TI_BEACON, MENU_BEACONS }, { TI_PROP, MENU_ONAIR },
  { TI_FORK, TILE_SET | MENU_CALIBRATION }, { TI_CWDEC, TILE_SET | MENU_CWDEC },
  { TI_CWSTRIP, TILE_SET | MENU_CWSTRIP }, { TI_SCANNER, TILE_SET | MENU_FT8HOP },
  { TI_LOG, TILE_SET | MENU_DIGI }, { TI_PERF, TILE_SET | MENU_DECAUDIO },
  { TI_DOWNLOAD, TILE_SET | MENU_LOADEIBI },
  { TI_GLOBE, TILE_SET | MENU_BPAREA }, { TI_PROP, TILE_SET | MENU_PROPAG },
};
static const TileEntry tileDisplay[] =
{
  { TI_BRIGHT, TILE_SET | MENU_BRIGHTNESS }, { TI_TILES, TILE_SET | MENU_MENUSTYLE },
  { TI_SCROLL, TILE_SET | MENU_SCROLL }, { TI_MOON, TILE_SET | MENU_SLEEPMODE },
  { TI_SLEEPTIMER, TILE_SET | MENU_SLEEP }, { TI_PALETTE, TILE_SET | MENU_THEME },
  { TI_LAYOUT, TILE_SET | MENU_UI }, { TI_ZOOM, TILE_SET | MENU_ZOOM },
  { TI_BATTERY, TILE_SET | MENU_BATTDISP },
};
static const TileEntry tileSystem[] =
{
  { TI_INFO, TILE_SET | MENU_ABOUT }, { TI_BT, TILE_SET | MENU_BLEMODE },
  { TI_CLOCK, TILE_SET | MENU_DATETIME }, { TI_CHIP, TILE_SET | MENU_DSP_PATCHES },
  { TI_KNOB, TILE_SET | MENU_KNOB },
  { TI_POWER, TILE_SET | MENU_OFFTIMER }, { TI_NETWORK, TILE_SET | MENU_TCPMODE },
  { TI_GLOBE, TILE_SET | MENU_UTCOFFSET }, { TI_FIRMWARE, TILE_SET | MENU_UPDATEFW },
  { TI_USB, TILE_SET | MENU_USBMODE }, { TI_WIFI, TILE_SET | MENU_WIFIMODE },
  { TI_PERF, TILE_SET | MENU_PERF }, { TI_FIRMWARE, TILE_SET | MENU_UPDNOTICE },
  { TI_SEEK, TILE_SET | MENU_ENC_ACCEL }, { TI_BTPOWER, TILE_SET | MENU_BLEPOWER },
};

static const TileCategory tileCategories[] =
{
  { "Tuning",    TI_DIAL,     tileTuning,  ITEM_COUNT(tileTuning)  },
  { "Audio",     TI_VOLUME,   tileAudio,   ITEM_COUNT(tileAudio)   },
  { "Memory",    TI_MEMORY,   tileMemory,  ITEM_COUNT(tileMemory)  },
  { "Ham & SWL", TI_HAM,        tileHam,     ITEM_COUNT(tileHam)     },
  { "Display",   TI_BRIGHT,   tileDisplay, ITEM_COUNT(tileDisplay) },
  { "System",    TI_SETTINGS, tileSystem,  ITEM_COUNT(tileSystem)  },
};

// Every menu item except Settings, and every settings item, has a tile
static_assert(ITEM_COUNT(tileTuning) + ITEM_COUNT(tileAudio) + ITEM_COUNT(tileMemory) +
              ITEM_COUNT(tileHam) + ITEM_COUNT(tileDisplay) + ITEM_COUNT(tileSystem) ==
              ITEM_COUNT(menu) - 1 + ITEM_COUNT(settings), "a tile for every menu item");

//
// RESONIK R4: the classic menu in the order of the tile groups (GitHub #4).
// Built from the tile table, so both menus always agree: the main menu
// lists the tiles that are menu items, then Settings; the Settings list the
// tiles that are settings. Each list remembers which group an item is in.
//
static uint8_t classicMenuOrder[ITEM_COUNT(menu)], classicMenuCat[ITEM_COUNT(menu)];
static uint8_t classicSetOrder[ITEM_COUNT(settings)], classicSetCat[ITEM_COUNT(settings)];

static void classicOrderInit()
{
  static bool done = false;
  if(done) return;
  done = true;
  int m = 0, st = 0;
  for(int c = 0; c < (int)ITEM_COUNT(tileCategories); c++)
    for(int i = 0; i < tileCategories[c].count; i++)
    {
      uint8_t id = tileCategories[c].items[i].id;
      if(id & TILE_SET) { classicSetCat[st] = c; classicSetOrder[st++] = id & ~TILE_SET; }
      else { classicMenuCat[m] = c; classicMenuOrder[m++] = id; }
    }
  classicMenuCat[m] = 0xFF;                 // Settings closes the main menu
  classicMenuOrder[m] = MENU_SETTINGS;
}

static int classicPos(const uint8_t *order, int count, int idx)
{
  for(int i = 0; i < count; i++) if(order[i] == idx) return(i);
  return(0);
}

//
// RESONIK R4: the classic menu has the same six groups as the tiles
// (GitHub #4): the top level lists the groups, a group lists its items after
// a Back row, and a setting goes back to its group when done
//
static int8_t classicCat = -1;
static int8_t classicSel = 0;

static int classicCount()
{
  return(classicCat < 0 ? (int)ITEM_COUNT(tileCategories) : tileCategories[classicCat].count + 1);
}

static const char *classicLabel(int i)
{
  if(classicCat < 0) return(tileCategories[i].label);
  if(!i) return("< Back");
  uint8_t id = tileCategories[classicCat].items[i - 1].id;
  return(id & TILE_SET ? settings[id & ~TILE_SET] : menu[id]);
}


// Where the tile menu is: tileCat -1 is the top level. Inside a category,
// tileSlot counts the tiles on screen: each page holds Back and five items.
static int8_t tileCat = -1;
static int8_t tileSlot = 0;
static uint16_t tileReturnCmd = 0;   // Command opened from a tile; when it ends, the tiles come back
static int8_t tileValueItem = 0;     // Its item in the category, for the value screen header

static int tileSlotCount(int cat)
{
  if(cat < 0) return(ITEM_COUNT(tileCategories));
  int n = tileCategories[cat].count;
  return((n - 1) / 5 * 6 + 1 + (n - 1) % 5 + 1);
}

static const char *tileLabel(uint8_t id)
{
  return(id & TILE_SET ? settings[id & ~TILE_SET] : menu[id]);
}

// Opening the menu comes back to the page used last, so Band then Mode
// (say) is one click each; Back leads to the six categories
void tileMenuOpen()
{
  tileReturnCmd = 0;
}

// After a click: a setting opened from the tiles that has just closed goes
// back to its category page, unless the press was a short one
void tileAfterClick(uint16_t prevCmd, bool shortPress)
{
  if(!tileReturnCmd) return;
  if(currentCmd == tileReturnCmd) return;           // Still open
  if(prevCmd == tileReturnCmd && currentCmd == CMD_NONE && (!shortPress || prevCmd == CMD_DATETIME || prevCmd == CMD_UPDATEFW))
    currentCmd = CMD_MENU;
  tileReturnCmd = 0;
}

void tileReturnCancel()
{
  tileReturnCmd = 0;
}

//
// RESONIK settings: band plan, automatic attenuation, menu style
//
uint8_t bandPlanIdx = BANDPLAN_AUTO_SSB;
const char *const bandPlanDesc[] = { "Off", "Scale", "Auto" };
uint8_t bandPlanArea = BP_AREA_R1;
const char *const bandPlanAreaDesc[] = { "All regions", "Region 1", "Region 2", "Region 3", "Iran (EP)", "UAE (A6)" };
int getTotalBandPlanModes() { return(ITEM_COUNT(bandPlanDesc)); }

uint8_t autoAttIdx = 1;
const char *const autoAttDesc[] = { "Off", "On" };

uint8_t menuStyleIdx = MENU_STYLE_TILES;   // Tiles by default (RESONIK)
const char *const menuStyleDesc[] = { "Classic", "Tiles" };
static const char *const knobDesc[] = { "20 clicks", "30 clicks" };
uint8_t freqLock = 0;
static const char *const freqLockDesc[] = { "Off", "On" };

// Performance (RESONIK R3): processor speed. Upstream runs at 80 MHz to save
// battery; faster makes the screen, menus and tuning feel quicker at the cost
// of battery time. The FT8 page still runs at 240 MHz while it is open.
uint8_t perfIdx = 0;
static const char *const perfDesc[] = { "80 MHz", "160 MHz", "240 MHz" };   // R4: short, fits the classic box
static const uint16_t perfMhz[] = { 80, 160, 240 };

void perfApply()
{
  if(perfIdx > 2) perfIdx = 0;
  if(getCpuFrequencyMhz() != perfMhz[perfIdx]) setCpuFrequencyMhz(perfMhz[perfIdx]);
}

// R5: the speed chosen in the setting. The radio runs at 240 MHz while Web
// Control is open in a browser or the FT8 or Digital page is open, whatever
// the setting; the Status page then says both (Mohammad, 21 Nov).
int perfSetMhz() { return(perfMhz[perfIdx > 2 ? 0 : perfIdx]); }

//
// FM Region Menu
//
const FMRegion fmRegions[] = {
  // 50uS de-emphasis
  { 0x1, "EU/JP/AU" },
  // 75uS de-emphasis
  { 0x2, "US" },
};

int getTotalFMRegions() { return(ITEM_COUNT(fmRegions)); }

//
// Mode Menu
//

const char *bandModeDesc[] = { "FM", "LSB", "USB", "AM", "CW" };

int getTotalModes() { return(ITEM_COUNT(bandModeDesc)); }

//
// FM Stereo Menu
//

uint8_t fmStereoIdx = FM_STEREO_AUTO;
const char *const fmStereoDesc[] = { "Auto", "Mono" };

int getTotalFMStereoModes() { return(ITEM_COUNT(fmStereoDesc)); }

bool audioClamp = AUDIO_MUTE >= 0;

uint8_t dspPatchesIdx = DSP_PATCHES_DEFAULT;

//
// Memory Menu
//

uint8_t memoryIdx = 0;
Memory newMemory;

//
// RDS Menu
//

uint8_t rdsModeIdx = 0;
const RDSMode rdsMode[] =
{
  { RDS_PS, "PS"},
  { RDS_PS | RDS_CT, "PS+CT" },
  { RDS_PS | RDS_PI, "PS+PI" },
  { RDS_PS | RDS_PI | RDS_CT, "PS+PI+CT" },
  { RDS_PS | RDS_PI | RDS_RT | RDS_PT, "ALL-CT EU" },    // R4: shorter, fits the classic box
  { RDS_PS | RDS_PI | RDS_RT | RDS_PT | RDS_RBDS, "ALL-CT US" },
  { RDS_PS | RDS_PI | RDS_RT | RDS_PT | RDS_CT, "ALL EU" },
  { RDS_PS | RDS_PI | RDS_RT | RDS_PT | RDS_CT | RDS_RBDS, "ALL US" },
  { RDS_OFF, "OFF"},
};

uint8_t getRDSMode() { return(rdsMode[rdsModeIdx].mode); }
int getTotalRDSModes() { return(ITEM_COUNT(rdsMode)); }

//
// Sleep Mode Menu
//

uint8_t sleepModeIdx = SLEEP_LOCKED;
const char *const sleepModeDesc[] =
{ "Locked", "Unlocked", "CPU Sleep" };

int getTotalSleepModes() { return(ITEM_COUNT(sleepModeDesc)); }

//
// Time Zone Menu (RESONIK): plain UTC offsets plus named zones with automatic
// summer time. Index 0 is UTC, the default (upstream defaulted to UTC-5).
// https://en.wikipedia.org/wiki/List_of_UTC_offsets
//
uint8_t utcOffsetIdx = 0;
const TimeZone timeZones[] =
{
  {    0, TZ_NONE, "UTC", "UTC", nullptr, "UTC" },  // Default: index 0
  {  -720, TZ_NONE, "UTC-12", "UTC-12", nullptr, nullptr },
  {  -660, TZ_NONE, "UTC-11", "UTC-11", nullptr, nullptr },
  {  -600, TZ_NONE, "UTC-10", "UTC-10", nullptr, nullptr },
  {  -600, TZ_NONE, "Honolulu", "HST", nullptr, "Pacific/Honolulu" },
  {  -570, TZ_NONE, "UTC-9:30", "UTC-9:30", nullptr, nullptr },
  {  -540, TZ_NONE, "UTC-9", "UTC-9", nullptr, nullptr },
  {  -540, TZ_US, "Anchorage", "AKST", "AKDT", "America/Anchorage" },
  {  -480, TZ_NONE, "UTC-8", "UTC-8", nullptr, nullptr },
  {  -480, TZ_US, "Los Angeles", "PST", "PDT", "America/Los_Angeles" },
  {  -420, TZ_NONE, "UTC-7", "UTC-7", nullptr, nullptr },
  {  -420, TZ_US, "Denver", "MST", "MDT", "America/Denver" },
  {  -420, TZ_NONE, "Phoenix", "MST", nullptr, "America/Phoenix" },
  {  -360, TZ_NONE, "UTC-6", "UTC-6", nullptr, nullptr },
  {  -360, TZ_US, "Chicago", "CST", "CDT", "America/Chicago" },
  {  -360, TZ_NONE, "Mexico City", "CST", nullptr, "America/Mexico_City" },
  {  -300, TZ_NONE, "UTC-5", "UTC-5", nullptr, nullptr },
  {  -300, TZ_US, "New York", "EST", "EDT", "America/New_York" },
  {  -240, TZ_NONE, "UTC-4", "UTC-4", nullptr, nullptr },
  {  -210, TZ_NONE, "UTC-3:30", "UTC-3:30", nullptr, nullptr },
  {  -180, TZ_NONE, "UTC-3", "UTC-3", nullptr, nullptr },
  {  -180, TZ_NONE, "Sao Paulo", "BRT", nullptr, "America/Sao_Paulo" },
  {  -180, TZ_NONE, "Argentina", "ART", nullptr, "America/Argentina/Buenos_Aires" },
  {  -150, TZ_NONE, "UTC-2:30", "UTC-2:30", nullptr, nullptr },
  {  -120, TZ_NONE, "UTC-2", "UTC-2", nullptr, nullptr },
  {   -60, TZ_NONE, "UTC-1", "UTC-1", nullptr, nullptr },
  {     0, TZ_NONE, "UTC+0", "UTC+0", nullptr, nullptr },
  {     0, TZ_EU, "London", "GMT", "BST", "Europe/London" },
  {     0, TZ_EU, "Lisbon", "WET", "WEST", "Europe/Lisbon" },
  {    60, TZ_NONE, "UTC+1", "UTC+1", nullptr, nullptr },
  {    60, TZ_EU, "Berlin/Paris", "CET", "CEST", "Europe/Berlin" },
  {    60, TZ_NONE, "Lagos", "WAT", nullptr, "Africa/Lagos" },
  {   120, TZ_NONE, "UTC+2", "UTC+2", nullptr, nullptr },
  {   120, TZ_EU, "Athens", "EET", "EEST", "Europe/Athens" },
  {   120, TZ_NONE, "Cape Town", "SAST", nullptr, "Africa/Johannesburg" },
  {   180, TZ_NONE, "UTC+3", "UTC+3", nullptr, nullptr },
  {   180, TZ_NONE, "Moscow", "MSK", nullptr, "Europe/Moscow" },
  {   180, TZ_NONE, "Istanbul", "TRT", nullptr, "Europe/Istanbul" },
  {   180, TZ_NONE, "Riyadh", "AST", nullptr, "Asia/Riyadh" },
  {   210, TZ_NONE, "UTC+3:30", "UTC+3:30", nullptr, nullptr },
  {   210, TZ_NONE, "Tehran", "IRST", nullptr, "Asia/Tehran" },
  {   240, TZ_NONE, "UTC+4", "UTC+4", nullptr, nullptr },
  {   240, TZ_NONE, "Dubai", "GST", nullptr, "Asia/Dubai" },
  {   240, TZ_NONE, "Muscat", "GST", nullptr, "Asia/Muscat" },
  {   270, TZ_NONE, "UTC+4:30", "UTC+4:30", nullptr, nullptr },
  {   270, TZ_NONE, "Kabul", "AFT", nullptr, "Asia/Kabul" },
  {   300, TZ_NONE, "UTC+5", "UTC+5", nullptr, nullptr },
  {   300, TZ_NONE, "Karachi", "PKT", nullptr, "Asia/Karachi" },
  {   330, TZ_NONE, "UTC+5:30", "UTC+5:30", nullptr, nullptr },
  {   330, TZ_NONE, "Delhi", "IST", nullptr, "Asia/Kolkata" },
  {   345, TZ_NONE, "UTC+5:45", "UTC+5:45", nullptr, nullptr },
  {   345, TZ_NONE, "Kathmandu", "NPT", nullptr, "Asia/Kathmandu" },
  {   360, TZ_NONE, "UTC+6", "UTC+6", nullptr, nullptr },
  {   360, TZ_NONE, "Dhaka", "BST", nullptr, "Asia/Dhaka" },
  {   390, TZ_NONE, "UTC+6:30", "UTC+6:30", nullptr, nullptr },
  {   420, TZ_NONE, "UTC+7", "UTC+7", nullptr, nullptr },
  {   420, TZ_NONE, "Bangkok", "ICT", nullptr, "Asia/Bangkok" },
  {   480, TZ_NONE, "UTC+8", "UTC+8", nullptr, nullptr },
  {   480, TZ_NONE, "Singapore", "SGT", nullptr, "Asia/Singapore" },
  {   480, TZ_NONE, "Beijing", "CST", nullptr, "Asia/Shanghai" },
  {   480, TZ_NONE, "Perth", "AWST", nullptr, "Australia/Perth" },
  {   525, TZ_NONE, "UTC+8:45", "UTC+8:45", nullptr, nullptr },
  {   540, TZ_NONE, "UTC+9", "UTC+9", nullptr, nullptr },
  {   540, TZ_NONE, "Tokyo", "JST", nullptr, "Asia/Tokyo" },
  {   570, TZ_NONE, "UTC+9:30", "UTC+9:30", nullptr, nullptr },
  {   570, TZ_AU, "Adelaide", "ACST", "ACDT", "Australia/Adelaide" },
  {   600, TZ_NONE, "UTC+10", "UTC+10", nullptr, nullptr },
  {   600, TZ_AU, "Sydney", "AEST", "AEDT", "Australia/Sydney" },
  {   600, TZ_NONE, "Brisbane", "AEST", nullptr, "Australia/Brisbane" },
  {   630, TZ_NONE, "UTC+10:30", "UTC+10:30", nullptr, nullptr },
  {   660, TZ_NONE, "UTC+11", "UTC+11", nullptr, nullptr },
  {   720, TZ_NONE, "UTC+12", "UTC+12", nullptr, nullptr },
  {   720, TZ_NZ, "Auckland", "NZST", "NZDT", "Pacific/Auckland" },
  {   765, TZ_NONE, "UTC+12:45", "UTC+12:45", nullptr, nullptr },
  {   780, TZ_NONE, "UTC+13", "UTC+13", nullptr, nullptr },
  {   825, TZ_NONE, "UTC+13:45", "UTC+13:45", nullptr, nullptr },
  {   840, TZ_NONE, "UTC+14", "UTC+14", nullptr, nullptr },
};

// Offsets of the upstream "UTCOffset" list (15-minute units), to migrate saved settings
static const int8_t legacyUtcOffsets[] =
{
  -48, -44, -40, -38, -36, -32, -28, -24, -20, -16, -14, -12, -10, -8, -4, 0, 4, 8, 12, 14, 16, 18, 20, 22, 23, 24, 26, 28, 32, 35, 36, 38, 40, 42, 44, 48, 51, 52, 55, 56
};

uint8_t timeZoneFromLegacyIndex(uint8_t idx)
{
  if(idx >= ITEM_COUNT(legacyUtcOffsets)) return(0);
  int16_t minutes = legacyUtcOffsets[idx] * 15;
  for(int i = 1 ; i < (int)ITEM_COUNT(timeZones) ; i++)
    if(!timeZones[i].iana && timeZones[i].stdMinutes == minutes) return(i);
  return(0);
}

const TimeZone *getCurrentTimeZone()
{
  if(utcOffsetIdx >= ITEM_COUNT(timeZones)) utcOffsetIdx = 0;
  return(&timeZones[utcOffsetIdx]);
}

// Current offset in 15-minute units, including summer time
int8_t getCurrentUTCOffset() { return(tzOffsetMinutes(getCurrentTimeZone(), time(NULL)) / 15); }
const char *getCurrentTimeZoneAbbr() { return(tzAbbr(getCurrentTimeZone(), time(NULL))); }
int getTotalUTCOffsets() { return(ITEM_COUNT(timeZones)); }

//
// Date/Time Menu
//
enum DateTimeField
{
  DATETIME_YEAR,
  DATETIME_MONTH,
  DATETIME_DAY,
  DATETIME_HOUR,
  DATETIME_MINUTE,
  DATETIME_SECOND,
  DATETIME_FIELD_COUNT,
};

static const uint16_t dateTimeMaxYear = 2105;
static uint8_t dateTimeField;
// Until a value is changed, the Date/Time screen follows the running clock
static bool dateTimeEdited;
static uint16_t dateTimeYear;
static uint8_t dateTimeMonth;
static uint8_t dateTimeDay;
static uint8_t dateTimeHour;
static uint8_t dateTimeMinute;
static uint8_t dateTimeSecond;

//
// UI Layout Menu
//
uint8_t uiLayoutIdx = 0;
const char *const uiLayoutDesc[] =
{ "Default", "S-Meter" };

int getTotalUILayouts() { return(ITEM_COUNT(uiLayoutDesc)); }

//
// USB Port Mode Menu
//

uint8_t usbModeIdx = USB_OFF;
const char *const usbModeDesc[] =
{ "Off", "Ad hoc", "CAT TS-2000", "FM-DX" };

int getTotalUSBModes() { return(ITEM_COUNT(usbModeDesc)); }

//
// TCP Port Mode Menu
//

uint8_t tcpModeIdx = TCP_OFF;
const char *const tcpModeDesc[] =
{ "Off", "Ad hoc", "CAT TS-2000", "FM-DX" };

int getTotalTCPModes() { return(ITEM_COUNT(tcpModeDesc)); }

//
// Bluetooth Mode Menu
//

uint8_t bleModeIdx = BLE_OFF;
static uint8_t bleModeMenuIdx = BLE_OFF;
const char *const bleModeDesc[] =
{ "Off", "Ad hoc", "CAT TS-2000", "FM-DX", "HID", "Unpair All" };

int getTotalBluetoothModes() { return(ITEM_COUNT(bleModeDesc)); }

//
// WiFi Mode Menu
//

uint8_t wifiModeIdx = NET_OFF;
const char *const wifiModeDesc[] =
{ "Off", "AP Only", "AP+Connect", "Connect", "Sync Only" };

int getTotalWiFiModes() { return(ITEM_COUNT(wifiModeDesc)); }

//
// Step Menu
//

// FM (Hz)
static const Step fmSteps[] =
{
  {   10000, "10k",   1 },
  {   50000, "50k",   5 },
  {  100000, "100k", 10 },
  {  200000, "200k", 20 },
  { 1000000, "1M",   10 },
};

// SSB (Hz)
static const Step ssbSteps[] =
{
  {    10, "10",  1  },
  {    25, "25",  1  },
  {    50, "50",  1  },
  {   100, "100", 1  },
  {   500, "500", 1  },
  {  1000, "1k",  1  },
  {  5000, "5k",  5  },
  {  9000, "9k",  9  },
  { 10000, "10k", 10 },
};

// AM (Hz)
static const Step amSteps[] =
{
  {    1000, "1k",    1 },
  {    5000, "5k",    5 },
  {    9000, "9k",    9 },
  {   10000, "10k",  10 },
  {   50000, "50k",  10 },
  {  100000, "100k", 10 },
  { 1000000, "1M",   10 },
};

// CW (Hz): fine steps, 10 Hz by default
static const Step cwSteps[] =
{
  {    10, "10",  1 },
  {    25, "25",  1 },
  {    50, "50",  1 },
  {   100, "100", 1 },
  {   500, "500", 1 },
  {  1000, "1k",  1 },
};

static const Step *steps[5] = { fmSteps, ssbSteps, ssbSteps, amSteps, cwSteps };
static const uint8_t defaultStepIdx[5] = { 2, 5, 5, 1, 0 };

static int getLastStep(int mode)
{
  switch(mode)
  {
    case FM:  return(LAST_ITEM(fmSteps));
    case LSB: return(LAST_ITEM(ssbSteps));
    case USB: return(LAST_ITEM(ssbSteps));
    case AM:  return(LAST_ITEM(amSteps));
    case CW:  return(LAST_ITEM(cwSteps));
  }

  return(0);
}

const Step *getCurrentStep()
{
  uint8_t idx = bands[bandIdx].currentStepIdx > getLastStep(currentMode) ? defaultStepIdx[currentMode] : bands[bandIdx].currentStepIdx;
  return(&steps[currentMode][idx]);
}

static uint8_t freqInputPos = 0;

static uint8_t getDefaultFreqInputPos(int step)
{
  return (uint8_t)(log10(step) * 2);
}

void resetFreqInputPos()
{
  freqInputPos = getDefaultFreqInputPos(getCurrentStep()->step);
}

uint8_t getFreqInputPos()
{
  // FM highlighting starts at 10 kHz; AM/SSB highlighting starts at 1 Hz.
  return freqInputPos - (currentMode == FM ? 8 : 0);
}

int getFreqInputStep()
{
  return (freqInputPos % 2 ? 5 : 1) * pow(10, freqInputPos / 2);
}

static uint8_t getMinFreqInputPos()
{
  return getDefaultFreqInputPos(steps[currentMode][0].step);
}

static uint8_t getMaxFreqInputPos()
{
  return (uint8_t)log10(getCurrentBand()->maximumFreq) * 2 - (currentMode == FM ? 2 : 0);
}

//
// Bandwidth Menu
//

static const Bandwidth fmBandwidths[] =
{
  { 0, "Auto", 0 }, // Automatic - default
  { 1, "110k", 110000 }, // Force wide (110 kHz) channel filter.
  { 2, "84k", 84000 },
  { 3, "60k", 60000 },
  { 4, "40k", 40000 }
};

static const Bandwidth ssbBandwidths[] =
{
  { 4, "0.5k", 500 },
  { 5, "1.0k", 1000 },
  { 0, "1.2k", 1200 },
  { 1, "2.2k", 2200 },
  { 2, "3.0k", 3000 },
  { 3, "4.0k", 4000 }
};

static const Bandwidth amBandwidths[] =
{
  { 4, "1.0k", 1000 },
  { 5, "1.8k", 1800 },
  { 3, "2.0k", 2000 },
  { 6, "2.5k", 2500 },
  { 2, "3.0k", 3000 },
  { 1, "4.0k", 4000 },
  { 0, "6.0k", 6000 }
};

static const Bandwidth *bandwidths[5] =
{
  fmBandwidths, ssbBandwidths, ssbBandwidths, amBandwidths, ssbBandwidths
};

// CW defaults to the narrow 0.5 kHz filter
static const uint8_t defaultBwIdx[5] = { 0, 4, 4, 4, 0 };

static int getLastBandwidth(int mode)
{
  switch(mode)
  {
    case FM:  return(LAST_ITEM(fmBandwidths));
    case LSB: return(LAST_ITEM(ssbBandwidths));
    case USB: return(LAST_ITEM(ssbBandwidths));
    case AM:  return(LAST_ITEM(amBandwidths));
    case CW:  return(LAST_ITEM(ssbBandwidths));
  }

  return(0);
}

static int8_t getCurrentBandwidthIdx()
{
  int8_t idx = bands[bandIdx].bandwidthIdx;
  return(idx<0 || idx>getLastBandwidth(currentMode)? defaultBwIdx[currentMode] : idx);
}

const Bandwidth *getCurrentBandwidth()
{
  return(&bandwidths[currentMode][getCurrentBandwidthIdx()]);
}

// CW tone pitch. The SI4732 CW filters are band-pass: 0.5k covers 250..750 Hz
// and 1.0k covers 500..1500 Hz, so the pitch sits in the middle of the filter.
int cwPitch()
{
  switch(getCurrentBandwidth()->idx)
  {
    case 4:  return(500);   // 0.5k
    case 5:  return(1000);  // 1.0k
    default: return(700);   // Wider low-pass filters
  }
}

const Bandwidth *getDefaultBandwidth()
{
  return(&bandwidths[currentMode][defaultBwIdx[currentMode]]);
}

static void setBandwidth()
{
  uint8_t idx = getCurrentBandwidth()->idx;

  switch(currentMode)
  {
    case FM:
      rx.setFmBandwidth(idx);
      break;
    case AM:
      rx.setBandwidth(idx, 1);
      break;
    case LSB:
    case USB:
    case CW:
      // Set Audio
      rx.setSSBAudioBandwidth(idx);
      // If audio bandwidth selected is about 2 kHz or below, it is
      // recommended to set Sideband Cutoff Filter to 0.
      rx.setSSBSidebandCutoffFilter(idx==0 || idx==4 || idx==5? 0 : 1);
      break;
  }
}

static int findBandwidth(uint8_t mode, uint32_t hz)
{
  for(int i = 0; i <= getLastBandwidth(mode); i++)
    if(bandwidths[mode][i].hz == hz) return i;
  return -1;
}

// R6: apply the current band's filter again after its index was changed
// directly (the beacon filter in Resonik.cpp)
void bandwidthReapply() { setBandwidth(); }

bool setBandwidthHz(uint32_t hz)
{
  const int idx = findBandwidth(currentMode, hz);
  if(idx < 0) return false;
  if(idx != getCurrentBandwidthIdx())
  {
    bands[bandIdx].bandwidthIdx = idx;
    setBandwidth();
    prefsRequestSave(SAVE_CUR_BAND);
  }
  return true;
}

static void showScanMessage()
{
  clearStationInfo();
  rssi = snr = 0;
  drawScreen();
  drawMessage("Scanning...");
}

static bool resolveScanSettings(uint32_t from, uint32_t to, uint32_t step, uint32_t bandwidth,
                                int &scanBand, int &bandwidthIdx)
{
  if(!step || from > to) return false;
  scanBand = -1;
  for(int i = 0; i < getTotalBands(); i++)
  {
    if(bands[i].defaultMode != FM && bands[i].defaultMode != AM) continue;
    if(!isFreqInBand(&bands[i], from) || !isFreqInBand(&bands[i], to)) continue;
    scanBand = i;
    break;
  }
  if(scanBand < 0) return false;
  const uint8_t mode = bands[scanBand].defaultMode;
  const uint32_t resolution = mode == FM ? 10000 : 1000;
  if(from % resolution || step % resolution) return false;
  if(!bandwidth) bandwidth = bandwidths[mode][defaultBwIdx[mode]].hz;
  bandwidthIdx = findBandwidth(mode, bandwidth);
  return bandwidthIdx >= 0;
}

bool scanBandRange(uint32_t from, uint32_t to, uint32_t step, uint32_t bandwidth,
                   ScanSample sample, void *context)
{
  int scanBand, bandwidthIdx;
  if(!sample || !resolveScanSettings(from, to, step, bandwidth, scanBand, bandwidthIdx)) return false;
  const uint8_t mode = bands[scanBand].defaultMode;

  showScanMessage();
  const int savedBandIdx = bandIdx;
  const Band savedBand = bands[scanBand];
  const uint32_t savedFrequency = currentFrequency;
  const bool savedMute = muteOn(MUTE_MAIN);
  // Keep audio muted through both band selections and the sweep.
  muteOn(MUTE_MAIN, true);
  bands[scanBand].bandMode = mode;
  bands[scanBand].currentFreq = from;
  bands[scanBand].currentStepIdx = defaultStepIdx[mode];
  bands[scanBand].bandwidthIdx = bandwidthIdx;
  selectBand(scanBand, false);
  seekStop = false;
  const bool complete = scanSweep(from, to, step, sample, context);

  bands[scanBand] = savedBand;
  bands[savedBandIdx].currentFreq = savedFrequency;
  selectBand(savedBandIdx, false);
  muteOn(MUTE_MAIN, savedMute);
  return complete;
}

// Seek mode. Pass true to toggle, false to return the current one
uint8_t seekMode(bool toggle)
{
  static uint8_t mode = SEEK_DEFAULT;

  mode = toggle ? (mode == SEEK_DEFAULT ? SEEK_SCHEDULE : SEEK_DEFAULT) : mode;

  // Use normal seek on FM or if there is no schedule loaded
  if(currentMode == FM || !eibiAvailable() || !clockAvailable())
    return(SEEK_DEFAULT);

  return(mode);
}

//
// Utility functions to change menu values
//

static inline int min(int x, int y) { return(x<y? x:y); }

static inline int wrap_range(int v, int enc, int vMin, int vMax)
{
  v += enc;
  v  = v>vMax? vMin + (v - vMax - 1) % (vMax - vMin + 1) : v<vMin? vMax - (vMin - v - 1) % (vMax - vMin + 1) : v;
  return(v);
}

static inline int clamp_range(int v, int enc, int vMin, int vMax)
{
  v += enc;
  v  = v>vMax? vMax : v<vMin? vMin : v;
  return(v);
}

static uint8_t dateTimeDaysInMonth(uint16_t year, uint8_t month)
{
  struct tm fields = {};
  fields.tm_year = year - 1900;
  fields.tm_mon = month;
  fields.tm_mday = 0;
  mktime(&fields);
  return(fields.tm_mday);
}

static void dateTimeRefresh()
{
  dateTimeYear = dateTimeMonth = dateTimeDay = 0;
  dateTimeHour = dateTimeMinute = dateTimeSecond = 0;

  if(!clockAvailable()) return;

  time_t now = time(NULL);
  struct tm fields;
  gmtime_r(&now, &fields);
  dateTimeHour = fields.tm_hour;
  dateTimeMinute = fields.tm_min;
  dateTimeSecond = fields.tm_sec;

  // A time-only RDS update does not provide a usable date.
  if(!clockGetDate(NULL, NULL, NULL, NULL)) return;

  dateTimeYear = min(fields.tm_year + 1900, dateTimeMaxYear);
  dateTimeMonth = fields.tm_mon + 1;
  dateTimeDay = fields.tm_mday;
}

static void dateTimeInit()
{
  dateTimeField = DATETIME_YEAR;
  dateTimeEdited = false;
  dateTimeRefresh();
}

static void doDateTime(int16_t enc)
{
  dateTimeEdited = true;
  bool dateMissing = dateTimeYear < CLOCK_MIN_YEAR || !dateTimeMonth || !dateTimeDay;
  if(dateMissing)
  {
    dateTimeYear = CLOCK_MIN_YEAR;
    dateTimeMonth = 1;
    dateTimeDay = 1;
    // The first step toward a higher value selects the minimum date value.
    if(dateTimeField <= DATETIME_DAY && enc > 0) enc--;
  }

  switch(dateTimeField)
  {
    case DATETIME_YEAR:   dateTimeYear   = clamp_range(dateTimeYear,   enc, CLOCK_MIN_YEAR, dateTimeMaxYear);break;
    case DATETIME_MONTH:  dateTimeMonth  = wrap_range(dateTimeMonth,  enc, 1, 12);break;
    case DATETIME_DAY:    dateTimeDay    = wrap_range(dateTimeDay,    enc, 1, dateTimeDaysInMonth(dateTimeYear, dateTimeMonth));break;
    case DATETIME_HOUR:   dateTimeHour   = wrap_range(dateTimeHour,   enc, 0, 23);break;
    case DATETIME_MINUTE: dateTimeMinute = wrap_range(dateTimeMinute, enc, 0, 59);break;
    case DATETIME_SECOND: dateTimeSecond = wrap_range(dateTimeSecond, enc, 0, 59);break;
  }

  // Keep the day valid when the month or year changes.
  if(dateTimeField <= DATETIME_MONTH)
    dateTimeDay = min(dateTimeDay, dateTimeDaysInMonth(dateTimeYear, dateTimeMonth));
}

static void clickDateTime(bool shortPress)
{
  if(!shortPress)
  {
    dateTimeField = (dateTimeField + 1) % DATETIME_FIELD_COUNT;
    return;
  }

  // Nothing changed: leave without setting the clock to the time the screen opened
  uint32_t epoch;
  if(dateTimeEdited &&
     clockUTCDateTimeToEpoch(dateTimeYear, dateTimeMonth, dateTimeDay,
                            dateTimeHour, dateTimeMinute, dateTimeSecond, &epoch))
    clockSetEpoch(epoch);

  currentCmd = CMD_NONE;
}

//
// Encoder input handlers
//

void doSelectDigit(int16_t enc)
{
  freqInputPos = clamp_range(freqInputPos, -enc, getMinFreqInputPos(), getMaxFreqInputPos());
}

void doVolume(int16_t enc)
{
  volume = clamp_range(volume, enc, 0, 63);
  rx.setVolume(volume);
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

static void clickVolume(bool shortPress)
{
  if(shortPress) muteOn(MUTE_MAIN, !muteOn(MUTE_MAIN)); else currentCmd = CMD_NONE;
}

static void clickSquelch(bool shortPress)
{
  if(shortPress)
  {
    if(currentSquelch[currentMode] & 0x7f)
      currentSquelch[currentMode] &= 0x80;
    else
      currentSquelch[currentMode] ^= 0x80;
    prefsRequestSave(SAVE_SETTINGS);
  }
  else
  {
    currentCmd = CMD_NONE;
  }
}

static void clickSeek(bool shortPress)
{
  if(shortPress) seekMode(true); else currentCmd = CMD_NONE;
}

static void clickScan(bool shortPress)
{
  if(shortPress)
  {
    showScanMessage();
    scanRun(currentFrequency, currentMode == FM ? 100000 : 10000);
  }
  else currentCmd = CMD_NONE;
}

static void doTheme(int16_t enc)
{
  themeIdx = wrap_range(themeIdx, enc, 0, getTotalThemes() - 1);
  prefsRequestSave(SAVE_SETTINGS);
}

static void doBandPlan(int16_t enc)
{
  bandPlanIdx = wrap_range(bandPlanIdx, enc, 0, LAST_ITEM(bandPlanDesc));
  prefsRequestSave(SAVE_SETTINGS);
}

static void doAutoAtt(int16_t enc)
{
  autoAttIdx = wrap_range(autoAttIdx, enc, 0, LAST_ITEM(autoAttDesc));
  autoAttReset();
  prefsRequestSave(SAVE_SETTINGS);
}

static void doMenuStyle(int16_t enc)
{
  menuStyleIdx = wrap_range(menuStyleIdx, enc, 0, LAST_ITEM(menuStyleDesc));
  prefsRequestSave(SAVE_SETTINGS);
}

static void doUILayout(int16_t enc)
{
  uiLayoutIdx = uiLayoutIdx > LAST_ITEM(uiLayoutDesc) ? UI_DEFAULT : wrap_range(uiLayoutIdx, enc, 0, LAST_ITEM(uiLayoutDesc));
  prefsRequestSave(SAVE_SETTINGS);
}

void doAvc(int16_t enc)
{
  // Only allow for AM and SSB modes
  if(currentMode==FM) return;

  // wrap_range expects to wrap a range of incremental numbers. avc instead is a range of all even numbers
  int8_t newAvcIdx = wrap_range((isSSB() ? SsbAvcIdx : AmAvcIdx) / 2, enc, 12 / 2, 90 / 2) * 2;
  if(isSSB())
  {
    SsbAvcIdx = newAvcIdx;
    if(enc && ssbAvcHold)
    {
      ssbAvcHold = false;
      rx.setSSBAutomaticVolumeControl(1);
    }
  }
  else
  {
    AmAvcIdx = newAvcIdx;
  }
  rx.setAvcAmMaxGain(newAvcIdx);
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

static void clickAvc(bool shortPress)
{
  if(shortPress && isSSB())
  {
    ssbAvcHold = !ssbAvcHold;
    rx.setSSBAutomaticVolumeControl(!ssbAvcHold);
  }
  else currentCmd = CMD_NONE;
}

void doFmRegion(int16_t enc)
{
  FmRegionIdx = wrap_range(FmRegionIdx, enc, 0, LAST_ITEM(fmRegions));
  if(currentMode==FM)
    rx.setFMDeEmphasis(fmRegions[FmRegionIdx].value);
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

//
// Apply the stereo setting. The receiver blends down to mono on its
// own as the signal gets worse, so forcing mono is a matter of moving
// the blend thresholds out of reach. This has to run again after every
// band change, because the FM tuner starts up with the defaults.
//
void applyFmStereo()
{
  if(currentMode!=FM) return;

  if(fmStereoIdx==FM_STEREO_MONO)
    rx.setFmStereoOff();
  else
    rx.setFmStereoOn();
}

void doFmStereo(int16_t enc)
{
  fmStereoIdx = wrap_range(fmStereoIdx, enc, 0, LAST_ITEM(fmStereoDesc));
  applyFmStereo();
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

static void doAntennaCapacitor()
{
  autoAntennaCapacitor = !autoAntennaCapacitor;
  if(currentMode != FM) selectBand(bandIdx, false);
  prefsRequestSave(SAVE_SETTINGS);
}

static uint8_t dspPatchSlots(uint8_t slots[PATCH_SET_COUNT + 1], uint8_t &selected)
{
  uint8_t count = 1;
  slots[0] = DSP_PATCHES_DEFAULT;
  selected = 0;
  for(uint8_t slot = 1; slot <= PATCH_SET_COUNT; slot++)
    if(patchesModes(slot))
    {
      if(slot == dspPatchesIdx) selected = count;
      slots[count++] = slot;
    }
  return count;
}

static void doDspPatches(int16_t enc)
{
  uint8_t slots[PATCH_SET_COUNT + 1], selected;
  uint8_t count = dspPatchSlots(slots, selected);
  if(!patchesSelect(slots[wrap_range(selected, enc, 0, count - 1)]))
    statusShow("Patch request busy", "Try again when finished");
}

void doCal(int16_t enc)
{
  if (currentMode == USB || currentMode == CW)
    bands[bandIdx].usbCal = clamp_range(bands[bandIdx].usbCal, 10*enc, -MAX_CAL, MAX_CAL);
  else if (currentMode == LSB)
    bands[bandIdx].lsbCal = clamp_range(bands[bandIdx].lsbCal, 10*enc, -MAX_CAL, MAX_CAL);
  // else: no calibration change for other modes

  // If in SSB mode set the SI4732/5 BFO value
  // This adjusts the BFO while in the calibration menu
  if(isSSB())
  {
    updateFrequency(currentFrequency, true);
    if(enc) prefsRequestSave(SAVE_CUR_BAND);
  }
}

void doBrt(int16_t enc)
{
  currentBrt = clamp_range(currentBrt, 5*enc, 10, 255);
  if(!sleepOn()) ledcWrite(PIN_LCD_BL, currentBrt);
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

static void doSleep(int16_t enc)
{
  currentSleep = clamp_range(currentSleep, 5*enc, 0, 255);
  prefsRequestSave(SAVE_SETTINGS);
}

static void doOffTimer(int16_t enc)
{
  if(!enc) return;
  offTimerMinutes = clamp_range(offTimerMinutes, 5 * enc, 0, 240);
  offTimerRestart();
  prefsRequestSave(SAVE_SETTINGS);
}

static void doSleepMode(int16_t enc)
{
  sleepModeIdx = wrap_range(sleepModeIdx, enc, 0, LAST_ITEM(sleepModeDesc));
  prefsRequestSave(SAVE_SETTINGS);
}

static void doUSBMode(int16_t enc)
{
  usbModeIdx = wrap_range(usbModeIdx, enc, 0, LAST_ITEM(usbModeDesc));
  prefsRequestSave(SAVE_SETTINGS);
}

static void doTCPMode(int16_t enc)
{
  tcpModeIdx = wrap_range(tcpModeIdx, enc, 0, LAST_ITEM(tcpModeDesc));
  prefsRequestSave(SAVE_SETTINGS);
}

static void doBleMode(int16_t enc)
{
  bleModeMenuIdx = wrap_range(bleModeMenuIdx, enc, 0, LAST_ITEM(bleModeDesc));
}

static void doWiFiMode(int16_t enc)
{
  wifiModeIdx = wrap_range(wifiModeIdx, enc, 0, LAST_ITEM(wifiModeDesc));
  prefsRequestSave(SAVE_SETTINGS);
}

static void clickBleMode(uint8_t mode, bool shortPress)
{
  currentCmd = CMD_NONE;
  bleModeIdx = mode;
  prefsRequestSave(SAVE_SETTINGS);
  bleInit(mode);
}

static void clickWiFiMode(uint8_t mode, bool shortPress)
{
  currentCmd = CMD_NONE;
  // R9: save the chosen mode now (it was saved 10 s later, so a quick
  // power-off kept the old mode)
  prefsRequestSave(SAVE_SETTINGS, true);
  wifiPopupRearm();        // R9: a new mode shows its QR box again
  netInit(mode);
}

void doRDSMode(int16_t enc)
{
  rdsModeIdx = wrap_range(rdsModeIdx, enc, 0, LAST_ITEM(rdsMode));
  if(currentMode==FM) rx.setRdsConfig(getRDSMode()!=RDS_OFF, 2, 2, 2, 2);
  if(!(getRDSMode() & RDS_CT) && !ntpIsAvailable()) clockReset();
  prefsRequestSave(SAVE_SETTINGS);
}

static void doUTCOffset(int16_t enc)
{
  utcOffsetIdx = wrap_range(utcOffsetIdx, enc, 0, LAST_ITEM(timeZones));
  prefsRequestSave(SAVE_SETTINGS);
}

static void doZoom(int16_t enc)
{
  zoomMenu = !zoomMenu;
  prefsRequestSave(SAVE_SETTINGS);
}

static void doEncoderAcceleration()
{
  encoderAcceleration = !encoderAcceleration;
  prefsRequestSave(SAVE_SETTINGS);
}

static void doScrollDir(int16_t enc)
{
  scrollDirection = (scrollDirection == 1) ? -1 : 1;
  prefsRequestSave(SAVE_SETTINGS);
}

uint8_t doAbout(int16_t enc)
{
  static uint8_t aboutScreen = 0;
  aboutScreen = clamp_range(aboutScreen, enc, 0, 2);
  return aboutScreen;
}

bool tuneToMemory(const Memory *memory)
{
  // Must have frequency
  if(!memory->freq) return(false);

  // Must have valid band index
  if(memory->band>=getTotalBands()) return(false);

  // Band must contain frequency and modulation
  if(!isMemoryInBand(&bands[memory->band], memory)) return(false);

  // Must differ from the current band, frequency and modulation
  if(memory->band==bandIdx && memory->freq==bands[bandIdx].currentFreq && memory->mode==bands[bandIdx].bandMode)
    return(true);

  // Use default step when changing modes
  if(bands[memory->band].bandMode != memory->mode)
    bands[memory->band].currentStepIdx = defaultStepIdx[memory->mode];

  // Load frequency and modulation from memory slot
  bands[memory->band].currentFreq = memory->freq;
  bands[memory->band].bandMode    = memory->mode;

  // Enable the new band
  selectBand(memory->band);

  // Switching bands must also save pending edits to the previous band.
  prefsRequestSave(SAVE_SETTINGS | SAVE_BANDS);
  return(true);
}

// The active VFO follows live tuning; capture it before saving or switching.
VfoState vfos[2] = {};
uint8_t vfoIdx = 0;
bool vfoInitialized = false;

VfoState captureVfo()
{
  const Band *band = getCurrentBand();
  return {
    currentFrequency,
    (uint8_t)bandIdx, currentMode, band->currentStepIdx, getCurrentBandwidthIdx()
  };
}

VfoState getVfo(uint8_t index)
{
  return index == vfoIdx ? captureVfo() : vfos[index];
}

static bool validVfo(const VfoState &vfo)
{
  if(vfo.band>=getTotalBands() || vfo.mode>=getTotalModes()) return(false);
  const Band &band = bands[vfo.band];
  if((vfo.mode==FM) != (band.bandType==FM_BAND_TYPE)) return(false);
  if(!isFreqInBand(&band, vfo.freq)) return(false);
  return(vfo.stepIdx>=0 && vfo.stepIdx<=getLastStep(vfo.mode) &&
         vfo.bandwidthIdx>=0 && vfo.bandwidthIdx<=getLastBandwidth(vfo.mode));
}

static void restoreVfo(bool drawLoadingPatch = true)
{
  const VfoState &vfo = vfos[vfoIdx];
  Band &band = bands[vfo.band];
  band.currentFreq = vfo.freq;
  band.bandMode = vfo.mode;
  band.currentStepIdx = vfo.stepIdx;
  band.bandwidthIdx = vfo.bandwidthIdx;
  selectBand(vfo.band, drawLoadingPatch);
}

void initVfo()
{
  if(vfoIdx<2 && validVfo(vfos[0]) && validVfo(vfos[1]))
    restoreVfo(false);
  else
  {
    selectBand(bandIdx, false);
    vfoIdx = 0;
    vfos[0] = vfos[1] = captureVfo();
    prefsRequestSave(SAVE_CUR_BAND);
  }
  vfoInitialized = true;
}

bool selectVfo(uint8_t index)
{
  if(index > 1) return false;
  if(index == vfoIdx) return true;
  vfos[vfoIdx] = captureVfo();
  vfoIdx = index;
  restoreVfo();
  prefsRequestSave(SAVE_SETTINGS | SAVE_BANDS);
  return true;
}

bool applyFrequency(uint32_t freq)
{
  if(!updateFrequency(freq, false)) return false;
  clearStationInfo();
  identifyFrequency(currentFrequency);
  return true;
}

bool setVfoFrequency(uint8_t index, uint32_t freq, int8_t preferredMode)
{
  if(index > 1 || preferredMode < -1 || preferredMode >= getTotalModes()) return false;
  const VfoState previous = getVfo(index);
  VfoState vfo = previous;
  const int band = findBand(freq, vfo.mode, vfo.band, preferredMode);
  if(band < 0) return false;
  vfo.band = band;
  if(preferredMode >= 0) vfo.mode = preferredMode;
  else if((vfo.mode == FM) != (bands[vfo.band].bandType == FM_BAND_TYPE))
    vfo.mode = bands[vfo.band].defaultMode;
  if(vfo.mode != previous.mode)
  {
    vfo.stepIdx = defaultStepIdx[vfo.mode];
    vfo.bandwidthIdx = defaultBwIdx[vfo.mode];
  }
  // Match hardware resolution even when updating the inactive VFO.
  const uint32_t resolution = vfo.mode == FM ? 10000 : vfo.mode == AM ? 1000 : 1;
  vfo.freq = freq / resolution * resolution;
  if(!validVfo(vfo)) return false;
  if(vfo.freq == previous.freq && vfo.band == previous.band && vfo.mode == previous.mode &&
     vfo.stepIdx == previous.stepIdx && vfo.bandwidthIdx == previous.bandwidthIdx) return true;

  if(index != vfoIdx)
  {
    vfos[index] = vfo;
    prefsRequestSave(SAVE_CUR_BAND);
    return true;
  }
  if(vfo.band == bandIdx && vfo.mode == currentMode)
  {
    if(!applyFrequency(vfo.freq)) return false;
    vfos[index] = captureVfo();
    prefsRequestSave(SAVE_CUR_BAND);
    return true;
  }

  vfos[index] = vfo;
  restoreVfo();
  prefsRequestSave(SAVE_SETTINGS | SAVE_BANDS);
  return true;
}

bool setMode(uint8_t mode)
{
  if(mode >= getTotalModes() || ((mode == FM) != (currentMode == FM))) return false;
  if(mode == currentMode) return true;
  bands[bandIdx].currentStepIdx = defaultStepIdx[mode];
  bands[bandIdx].bandwidthIdx = defaultBwIdx[mode];
  bands[bandIdx].bandMode = mode;
  selectBand(bandIdx);
  prefsRequestSave(SAVE_CUR_BAND);
  return true;
}

void copyVfo()
{
  vfos[vfoIdx] = captureVfo();
  vfos[vfoIdx ^ 1] = vfos[vfoIdx];
  // Save both bands: they may contain pending edits from before the switch.
  prefsRequestSave(SAVE_SETTINGS | SAVE_BANDS);
}

static void clickVfo(bool shortPress)
{
  if(shortPress) copyVfo();
  else selectVfo(vfoIdx ^ 1);
}

static void doMemory(int16_t enc)
{
  memoryIdx = wrap_range(memoryIdx, enc, 0, getTotalMemories() - 1);
  Memory memory = getMemory(memoryIdx);
  if(!tuneToMemory(&memory)) tuneToMemory(&newMemory);
}

static void clickMemory(uint8_t idx, bool shortPress)
{
  // Must have a valid index
  if(idx>=getTotalMemories()) return;

  if(shortPress)
  {
    // If clicking on an empty memory slot, save to it
    Memory memory = getMemory(idx);
    if(!memory.freq) memory = newMemory;
    // Otherwise, delete memory slot contents
    else memory.freq = 0;
    setMemory(idx, memory);
    prefsRequestSave(SAVE_MEMORIES);
  }
  // On a click, do nothing, slot already activated in doMemory()
  else currentCmd = CMD_NONE;
}

void doStep(int16_t enc)
{
  uint8_t idx = bands[bandIdx].currentStepIdx;

  idx = wrap_range(idx, enc, 0, getLastStep(currentMode));
  bands[bandIdx].currentStepIdx = idx;

  rx.setFrequencyStep(isSSB()? 0 : freqFromHz(steps[currentMode][idx].step, currentMode));

  // Set seek spacing
  if(currentMode==FM)
    rx.setSeekFmSpacing(steps[currentMode][idx].spacing);
  else
    rx.setSeekAmSpacing(steps[currentMode][idx].spacing);
  if(enc) prefsRequestSave(SAVE_CUR_BAND);
}

//
// Automatic attenuation (RESONIK), AM only and only while AGC is On.
// Very strong signals overload the receiver front end and cause distortion
// and mixing products; the SI4732 AGC alone does not always prevent that.
// When the signal stays above ATT_HIGH, add attenuation in steps; when it
// stays below ATT_LOW (for example after tuning to a weak station), remove it.
//
#define ATT_HIGH       65   // dBuV: engage or increase attenuation above this
#define ATT_LOW        40   // dBuV: decrease attenuation below this
#define ATT_STEP        6   // Attenuation index step (SI4732 range 0..36)
#define ATT_MAX        36
#define ATT_STRONG_N    3   // Consecutive strong readings before acting (~1.2 s each)
#define ATT_WEAK_N      2   // Consecutive weak readings before releasing

uint8_t autoAttLevel = 0;
static uint8_t autoAttStrong = 0, autoAttWeak = 0;

void autoAttReset()
{
  if(autoAttLevel && currentMode == AM && !agcIdx)
    rx.setAutomaticGainControl(0, 0);
  autoAttLevel = 0;
  autoAttStrong = autoAttWeak = 0;
}

// Called with each new RSSI reading. Returns true if the display should update.
bool autoAttTick(uint8_t rssiNow)
{
  if(!autoAttIdx || currentMode != AM || agcIdx)
  {
    if(autoAttLevel) autoAttReset();
    return(false);
  }

  uint8_t level = autoAttLevel;
  autoAttStrong = rssiNow >= ATT_HIGH ? autoAttStrong + 1 : 0;
  autoAttWeak   = rssiNow <  ATT_LOW  ? autoAttWeak + 1 : 0;

  if(autoAttStrong >= ATT_STRONG_N && level < ATT_MAX)
  {
    level = level + ATT_STEP > ATT_MAX ? ATT_MAX : level + ATT_STEP;
    autoAttStrong = 0;
  }
  else if(autoAttWeak >= ATT_WEAK_N && level)
  {
    level = level > ATT_STEP ? level - ATT_STEP : 0;
    autoAttWeak = 0;
  }

  if(level == autoAttLevel) return(false);
  autoAttLevel = level;
  // AGC off with a fixed attenuation, or back to normal AGC
  rx.setAutomaticGainControl(level ? 1 : 0, level);
  return(true);
}

void doAgc(int16_t enc)
{
  if(currentMode==FM)
    agcIdx = FmAgcIdx = wrap_range(FmAgcIdx, enc, 0, 27);
  else if(isSSB())
    agcIdx = SsbAgcIdx = wrap_range(SsbAgcIdx, enc, 0, 1);
  else
    agcIdx = AmAgcIdx = wrap_range(AmAgcIdx, enc, 0, 37);

  // Process agcIdx to generate disableAgc and agcIdx
  // agcIdx     0 1 2 3 4 5 6  ..... n    (n:    FM = 27, AM = 37, SSB = 1)
  // agcNdx     0 0 1 2 3 4 5  ..... n -1 (n -1: FM = 26, AM = 36, SSB = 0)
  // disableAgc 0 1 1 1 1 1 1  ..... 1

  // if true, disable AGC; else, AGC is enabled
  disableAgc = agcIdx>0? 1 : 0;
  agcNdx     = agcIdx>1? agcIdx - 1 : 0;

  // Configure SI4732/5 (if agcNdx = 0, no attenuation)
  rx.setAutomaticGainControl(disableAgc, agcNdx);
  // The user's setting (or a new band/mode) takes over from automatic attenuation
  autoAttLevel = 0;
  autoAttStrong = autoAttWeak = 0;
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

void doMode(int16_t enc)
{
  // Cannot change away from FM mode
  if(currentMode==FM) return;

  // Change AM/LSB/USB/CW modes, do not allow FM mode
  uint8_t mode = currentMode;
  do
    mode = wrap_range(mode, enc, 0, LAST_ITEM(bandModeDesc));
  while(mode==FM);
  setMode(mode);
}

void doSquelch(int16_t enc)
{
  uint8_t squelchParam = currentSquelch[currentMode] & 0x80;
  uint8_t squelchValue = currentSquelch[currentMode] & 0x7f;
  currentSquelch[currentMode] = squelchParam | clamp_range(squelchValue, enc, 0, 0x7f);
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

void doSoftMute(int16_t enc)
{
  // Nothing to do if FM mode
  if(currentMode==FM) return;

  if(isSSB())
    softMuteMaxAttIdx = SsbSoftMuteIdx = wrap_range(SsbSoftMuteIdx, enc, 0, 32);
  else
    softMuteMaxAttIdx = AmSoftMuteIdx = wrap_range(AmSoftMuteIdx, enc, 0, 32);

  rx.setAmSoftMuteMaxAttenuation(softMuteMaxAttIdx);
  if(enc) prefsRequestSave(SAVE_SETTINGS);
}

void doBand(int16_t enc)
{
  // Save current band settings
  bands[bandIdx].bandMode = currentMode;

  // Change band
  bandIdx = wrap_range(bandIdx, enc, 0, LAST_ITEM(bands));

  // Enable the new band
  selectBand(bandIdx);
  prefsRequestSave(SAVE_SETTINGS | SAVE_BANDS);
}

void doBandwidth(int16_t enc)
{
  uint8_t idx = bands[bandIdx].bandwidthIdx;

  idx = wrap_range(idx, enc, 0, getLastBandwidth(currentMode));
  bands[bandIdx].bandwidthIdx = idx;
  setBandwidth();
  // CW: the pitch follows the filter, so retune to keep the signal centred
  if(currentMode == CW) updateFrequency(currentFrequency, true);
  if(enc) prefsRequestSave(SAVE_CUR_BAND);
}

//
// Handle encoder input in menu
//

static void doMenu(int16_t enc)
{
  if(menuStyleIdx == MENU_STYLE_TILES)
    tileSlot = wrap_range(tileSlot, enc, 0, tileSlotCount(tileCat) - 1);
  else
    classicSel = wrap_range(classicSel, enc, 0, classicCount() - 1);
}

static void clickMenuItem(int cmd, bool shortPress);
static void clickSettings(int cmd, bool shortPress);

// Open item `item` of group `cat`, for the tiles and the classic menu alike
static void openGroupItem(int cat, int item)
{
  uint8_t id = tileCategories[cat].items[item].id;
  tileValueItem = item;
  if(id & TILE_SET)
  {
    settingsIdx = id & ~TILE_SET;
    clickSettings(settingsIdx, false);
  }
  else
  {
    menuIdx = id;
    clickMenuItem(menuIdx, false);
  }

  // Items that do nothing in this mode stay on the page and say why
  if(currentCmd == CMD_NONE)
  {
    const char *why = nullptr;
    if(id == MENU_AVC || id == MENU_SOFTMUTE) why = currentMode == FM ? "Not used in FM" : nullptr;
    else if(id == (TILE_SET | MENU_CALIBRATION)) why = !isSSB() ? "For LSB, USB and CW" : nullptr;
    if(why)
    {
      statusShow(tileLabel(id), why);
      currentCmd = CMD_MENU;
      return;
    }
  }

  // Settings opened from the tiles come back to their page when done. Radio
  // controls (Band, Mode, Step, Volume...) are used on the normal screen
  // with its frequency and scale, and close the menu like the classic one.
  tileReturnCmd = !(id & TILE_SET) || currentCmd == CMD_MENU || currentCmd == CMD_NONE ? 0 : currentCmd;
}

static void clickMenu(int cmd, bool shortPress)
{
  if(menuStyleIdx != MENU_STYLE_TILES)
  {
    if(shortPress) { currentCmd = CMD_NONE; return; }
    if(classicCat < 0) { classicCat = classicSel; classicSel = 1; return; }
    if(!classicSel) { classicSel = classicCat; classicCat = -1; return; }
    openGroupItem(classicCat, classicSel - 1);
    return;
  }

  // Tile menu: a short press closes it from any page
  if(shortPress)
  {
    currentCmd = CMD_NONE;
    return;
  }

  // Top level: open the category, on its first item
  if(tileCat < 0)
  {
    tileCat = tileSlot;
    tileSlot = 1;
    return;
  }

  // Back: return to the top level on this category
  if(tileSlot % 6 == 0)
  {
    tileSlot = tileCat;
    tileCat = -1;
    return;
  }

  // An item: run it as the classic menu would
  openGroupItem(tileCat, tileSlot / 6 * 5 + tileSlot % 6 - 1);
}

static void clickMenuItem(int cmd, bool shortPress)
{
  // No command yet
  currentCmd = CMD_NONE;

  switch(cmd)
  {
    case MENU_STEP:     currentCmd = CMD_STEP;      break;
    case MENU_SEEK:     currentCmd = CMD_SEEK;      break;
    case MENU_MODE:     currentCmd = CMD_MODE;      break;
    case MENU_BW:       currentCmd = CMD_BANDWIDTH; break;
    case MENU_AGC_ATT:  currentCmd = CMD_AGC;       break;
    case MENU_BAND:     currentCmd = CMD_BAND;      break;
    case MENU_SETTINGS: currentCmd = CMD_SETTINGS;  break;
    case MENU_BEACONS:  currentCmd = CMD_BEACON;    break;
    case MENU_MEMSCAN:  memScanStart();             break;
    case MENU_SCANNER:  bandScanStart();            break;
    case MENU_FREQPAD:  freqPadOpen();              break;
    case MENU_BANDVIEW: bandViewOpen();             break;
    case MENU_AUTOSTORE: currentCmd = CMD_NONE; autoStoreRun(); break;
    case MENU_ONAIR:    onAirOpen();                break;
    case MENU_SQUELCH:  currentCmd = CMD_SQUELCH;   break;
    case MENU_VOLUME:   currentCmd = CMD_VOLUME;    break;
    case MENU_VFO:      clickVfo(shortPress);       break;

    case MENU_MEMORY:
      currentCmd = CMD_MEMORY;
      newMemory.freq  = currentFrequency;
      newMemory.mode  = currentMode;
      newMemory.band  = bandIdx;
      doMemory(0);
      break;

    case MENU_SOFTMUTE:
      // No soft mute in FM mode
      if(currentMode!=FM) currentCmd = CMD_SOFTMUTE;
      break;

    case MENU_AVC:
      // No AVC in FM mode
      if(currentMode!=FM) currentCmd = CMD_AVC;
      break;

    case MENU_SCAN:
      // Run a band scan around current frequency with the same
      // step as scale resolution (10kHz for AM, 100kHz for FM)
      currentCmd = CMD_SCAN;
      clickScan(true);
      break;
  }
}

static void doSettings(int16_t enc)
{
  classicOrderInit();
  int pos = classicPos(classicSetOrder, ITEM_COUNT(settings), settingsIdx);
  settingsIdx = classicSetOrder[wrap_range(pos, enc, 0, LAST_ITEM(settings))];
}

static void clickSettings(int cmd, bool shortPress)
{
  // No command yet
  currentCmd = CMD_NONE;

  switch(cmd)
  {
    case MENU_BRIGHTNESS: currentCmd = CMD_BRT; break;
    case MENU_CALIBRATION:
      if(isSSB()) currentCmd = CMD_CAL;
      break;
    case MENU_THEME:      currentCmd = CMD_THEME;      break;
    case MENU_UI:         currentCmd = CMD_UI;         break;
    case MENU_RDS:        currentCmd = CMD_RDS;        break;
    case MENU_DATETIME:
      dateTimeInit();
      currentCmd = CMD_DATETIME;
      break;
    case MENU_ZOOM:       currentCmd = CMD_ZOOM;       break;
    case MENU_ENC_ACCEL:  currentCmd = CMD_ENC_ACCEL;  break;
    case MENU_SCROLL:     currentCmd = CMD_SCROLL;     break;
    case MENU_OFFTIMER:
      if(shortPress) receiverShutdown();
      else currentCmd = CMD_OFFTIMER;
      break;
    case MENU_SLEEP:      currentCmd = CMD_SLEEP;      break;
    case MENU_SLEEPMODE:  currentCmd = CMD_SLEEPMODE;  break;
    case MENU_UTCOFFSET:  currentCmd = CMD_UTCOFFSET;  break;
    case MENU_USBMODE:    currentCmd = CMD_USBMODE;    break;
    case MENU_TCPMODE:    currentCmd = CMD_TCPMODE;    break;
    case MENU_BLEMODE:
      bleModeMenuIdx = bleModeIdx;
      currentCmd = CMD_BLEMODE;
      break;
    case MENU_WIFIMODE:   wifiSetupOpen();             break;
    case MENU_FM_REGION:  currentCmd = CMD_FM_REGION; break;
    case MENU_FM_STEREO:  currentCmd = CMD_FM_STEREO; break;
    case MENU_ANTCAP:     currentCmd = CMD_ANTCAP;    break;
    case MENU_DSP_PATCHES: currentCmd = CMD_DSP_PATCHES; break;
    case MENU_ABOUT:      currentCmd = CMD_ABOUT;     break;
    case MENU_KNOB:       currentCmd = CMD_KNOB;      break;
    case MENU_FREQLOCK:   currentCmd = CMD_FREQLOCK;  break;
    case MENU_PERF:       currentCmd = CMD_PERF;      break;
    case MENU_UPDNOTICE:  currentCmd = CMD_UPDSET;    break;
    case MENU_BATTDISP:   currentCmd = CMD_BATTDISP;  break;
    case MENU_DIGI:       digiPageOpen();             break;
    case MENU_QTH:        locatorOpen();              break;
    case MENU_CALLSIGN:   callsignOpen();             break;
    case MENU_PSKREP:     currentCmd = CMD_PSKREP;    break;
    case MENU_WSPRNET:    currentCmd = CMD_WSPRNET;   break;
    case MENU_DECAUDIO:   currentCmd = CMD_DECAUDIO;  break;
    case MENU_AMP_CLASS:  currentCmd = CMD_AMP_CLASS; break;
    case MENU_FT8HOP:     currentCmd = CMD_FT8HOP;    break;
    case MENU_BLEPOWER:   currentCmd = CMD_BLEPOWER;  break;
    case MENU_BANDPLAN:   currentCmd = CMD_BANDPLAN;  break;
    case MENU_BPAREA:     currentCmd = CMD_BPAREA;    break;
    case MENU_AUTOATT:    currentCmd = CMD_AUTOATT;   break;
    case MENU_MENUSTYLE:  currentCmd = CMD_MENUSTYLE; break;
    case MENU_LOGGER:     currentCmd = CMD_LOGGER;    break;
    case MENU_CWDEC:      cwPageOpen();               break;
    case MENU_FT8:        ft8PageOpen();              break;
    case MENU_WSPR:       wsprPageOpen();             break;
    case MENU_CWSTRIP:    currentCmd = CMD_CWSTRIP;   break;
    case MENU_PROPAG:
      // R6: fetched in the background; the page shows progress and errors
      currentCmd = CMD_PROPAG;
      propagationOpen();
      break;
    case MENU_UPDATEFW:
      updateFwIdx = 0;
      currentCmd = CMD_UPDATEFW;
      break;

    case MENU_LOADEIBI:
      eibiLoadSchedule();
      break;
  }
}

// Status messages over the tiles, so warnings are not hidden by the menu
static void tileDrawStatus()
{
  if(!statusLines[0][0] && !statusLines[1][0]) return;
  bool two = statusLines[0][0] && statusLines[1][0];
  int h = two ? 44 : 26, y = 168 - h;
  spr.fillRoundRect(8, y, 304, h, 8, TILE_NAVY);
  spr.drawRoundRect(8, y, 304, h, 8, tileColors[2]);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(0xFFFF);
  if(two)
  {
    spr.drawString(statusLines[0], 160, y + 12, tileFont(false));
    spr.setTextColor(tileColors[2]);
    spr.drawString(statusLines[1], 160, y + 31, tileFont(true));
  }
  else spr.drawString(statusLines[0][0] ? statusLines[0] : statusLines[1], 160, y + h / 2, tileFont(false));
}

bool doSideBar(uint16_t cmd, int16_t enc, int16_t enca)
{
  // Ignore idle encoder
  if(!enc) return(false);

  switch(cmd)
  {
    // Menus and list-based options must take scrollDirection into account
    case CMD_MENU:       doMenu(scrollDirection * enc);break;
    case CMD_MODE:       doMode(scrollDirection * enc);break;
    case CMD_STEP:       doStep(scrollDirection * enc);break;
    case CMD_AGC:        doAgc(enc);break;
    case CMD_BANDWIDTH:  doBandwidth(scrollDirection * enc);break;
    case CMD_VOLUME:     doVolume(enca);break;
    case CMD_SOFTMUTE:   doSoftMute(enc);break;
    case CMD_BAND:       doBand(scrollDirection * enc);break;
    case CMD_AVC:        doAvc(enc);break;
    case CMD_FM_REGION:  doFmRegion(scrollDirection * enc);break;
    case CMD_FM_STEREO:  doFmStereo(scrollDirection * enc);break;
    case CMD_ANTCAP:     doAntennaCapacitor();break;
    case CMD_DSP_PATCHES: doDspPatches(scrollDirection * enc);break;
    case CMD_SETTINGS:   doSettings(scrollDirection * enc);break;
    case CMD_BRT:        doBrt(enca);break;
    case CMD_CAL:        doCal(enca);break;
    case CMD_THEME:      doTheme(scrollDirection * enc);break;
    case CMD_UI:         doUILayout(scrollDirection * enc);break;
    case CMD_BANDPLAN:   doBandPlan(scrollDirection * enc);break;
    case CMD_AUTOATT:    doAutoAtt(scrollDirection * enc);break;
    case CMD_MENUSTYLE:  doMenuStyle(scrollDirection * enc);break;
    case CMD_CWSTRIP:
      cwStripIdx = wrap_range(cwStripIdx, scrollDirection * enc, 0, 1);
      prefsRequestSave(SAVE_SETTINGS);
      break;
    case CMD_UPDSET:
      updNoticeIdx = wrap_range(updNoticeIdx, scrollDirection * enc, 0, 1);
      prefsRequestSave(SAVE_SETTINGS);
      break;
    case CMD_UPDNOTICE:  updNoticeTurn(scrollDirection * enc); break;
    case CMD_FREQPAD:    freqPadTurn(scrollDirection * enc); break;
    case CMD_LOCATOR:    locatorTurn(scrollDirection * enc); break;
    case CMD_CALLSIGN:   callsignTurn(scrollDirection * enc); break;
    case CMD_ONAIR:      onAirTurn(scrollDirection * enc); break;
    case CMD_BANDVIEW:   bandViewTurn(scrollDirection * enc); break;
    case CMD_WIZARD:     wizardTurn(scrollDirection * enc); break;
    case CMD_BATTDISP:
      battDispIdx = wrap_range(battDispIdx, scrollDirection * enc, 0, 3);
      prefsRequestSave(SAVE_SETTINGS);
      break;
    case CMD_DECAUDIO:
      decAudioIdx = wrap_range(decAudioIdx, scrollDirection * enc, 0, 1);
      prefsRequestSave(SAVE_SETTINGS);
      break;
    case CMD_AMP_CLASS:
      if(enc && setAmpClassD(!ampClassD)) prefsRequestSave(SAVE_SETTINGS);
      break;
    case CMD_FT8HOP:
      if(enc) { ft8HopIdx = !ft8HopIdx; prefsRequestSave(SAVE_SETTINGS); }
      break;
    case CMD_PSKREP:
      if(enc) { pskRepIdx = (pskRepIdx + (enc > 0 ? 1 : 2)) % 3; prefsRequestSave(SAVE_SETTINGS); }
      break;
    case CMD_WSPRNET:
      if(enc) { wsprNetIdx = (wsprNetIdx + (enc > 0 ? 1 : 2)) % 3; prefsRequestSave(SAVE_SETTINGS); }
      break;
    case CMD_BPAREA:
      bandPlanArea = wrap_range(bandPlanArea, scrollDirection * enc, 0, BP_AREA_COUNT - 1);
      if(bandPlanArea == BP_AREA_IRAN) statusShow("Iran (EP)", "No 160, 80 or 30 m");
      prefsRequestSave(SAVE_SETTINGS);
      break;
    case CMD_FREQLOCK:
      freqLock = !freqLock;
      statusShow(freqLock ? "Frequency locked" : "Frequency unlocked",
                 freqLock ? "Knob sets the volume" : nullptr);
      prefsRequestSave(SAVE_SETTINGS);
      break;
    case CMD_PERF:
      perfIdx = wrap_range(perfIdx, scrollDirection * enc, 0, 2);
      perfApply();
      prefsRequestSave(SAVE_SETTINGS);
      break;
    case CMD_WIFIPOWER:
      wifiSetPowerIndex(wrap_range(wifiPowerIndex(), scrollDirection * enc, 0, wifiPowerCount - 1));
      prefsRequestSave(SAVE_SETTINGS);
      break;
    case CMD_BLEPOWER:
      bleSetPowerIndex(wrap_range(blePowerIndex(), scrollDirection * enc, 0, blePowerCount - 1));
      prefsRequestSave(SAVE_SETTINGS);
      break;
    case CMD_KNOB:
      // 20-click knobs count full steps, 30-click knobs half steps
      setEncoderHalfStep(!encoderHalfStep);
      prefsRequestSave(SAVE_SETTINGS);
      break;
    case CMD_LOGGER:
      loggerIdx = wrap_range(loggerIdx, scrollDirection * enc, 0, LOG_CLEAR);
      if(loggerIdx != LOG_CLEAR) prefsRequestSave(SAVE_SETTINGS);
      break;
    case CMD_BEACON:
      beaconMenuSet(wrap_range(beaconMenuIdx(), scrollDirection * enc, 0, BEACON_MENU_COUNT - 1));
      break;
    case CMD_PROPAG:     break;
    case CMD_RDS:        doRDSMode(scrollDirection * enc);break;
    case CMD_MEMORY:     doMemory(scrollDirection * enca);break;
    case CMD_OFFTIMER:   doOffTimer(enca);break;
    case CMD_SLEEP:      doSleep(enca);break;
    case CMD_SLEEPMODE:  doSleepMode(scrollDirection * enc);break;
    case CMD_USBMODE:    doUSBMode(scrollDirection * enc);break;
    case CMD_TCPMODE:    doTCPMode(scrollDirection * enc);break;
    case CMD_BLEMODE:    doBleMode(scrollDirection * enc);break;
    case CMD_WIFIMODE:   doWiFiMode(scrollDirection * enc);break;
    case CMD_ZOOM:       doZoom(enc);break;
    case CMD_ENC_ACCEL:  doEncoderAcceleration();break;
    case CMD_SCROLL:     doScrollDir(enc);break;
    case CMD_UTCOFFSET:  doUTCOffset(scrollDirection * enc);break;
    case CMD_DATETIME:   doDateTime(enc);break;
    case CMD_SQUELCH:    doSquelch(enca);break;
    case CMD_UPDATEFW:   updateFwIdx = wrap_range(updateFwIdx, scrollDirection * enc, 0, LAST_ITEM(updateFwActions));break;
    case CMD_ABOUT:      doAbout(enc);break;
    default:             return(false);
  }

  // Encoder input handled
  return(true);
}

bool clickHandler(uint16_t cmd, bool shortPress)
{
  switch(cmd)
  {
    case CMD_MENU:     clickMenu(menuIdx, shortPress);break;
    case CMD_CWDEC:
      // CW decoder page: R6: click steps through the filters (the note
      // finder then searches the new passband), a short press leaves
      if(shortPress) currentCmd = CMD_NONE;
      else doBandwidth(1);
      break;
    case CMD_WIFISETUP:
      wifiSetupClick(shortPress);
      break;
    case CMD_UPDNOTICE:  updNoticeClick(shortPress); break;
    case CMD_FREQPAD:    freqPadClick(shortPress); break;
    case CMD_LOCATOR:    locatorClick(shortPress); break;
    case CMD_CALLSIGN:   callsignClick(shortPress); break;
    case CMD_ONAIR:      onAirClick(shortPress); break;
    case CMD_DIGI:       digiClick(shortPress); break;
    case CMD_BANDVIEW:   bandViewClick(shortPress); break;
    case CMD_WIZARD:     wizardClick(shortPress); break;
    case CMD_PROPAG:
      // R6: click fetches again, a short press leaves
      if(shortPress) currentCmd = CMD_NONE;
      else propagationClick();
      break;
    case CMD_FT8:
      // FT8 page: click clears the list, a short press leaves
      if(shortPress) currentCmd = CMD_NONE;
      else ft8Clear();
      break;
    case CMD_SETTINGS: clickSettings(settingsIdx, shortPress);break;
    case CMD_UPDATEFW:
      // Click runs Check or Update; a short press leaves
      if(shortPress) currentCmd = CMD_NONE;
      else otaRequestLatest(updateFwIdx == 1);
      break;
    case CMD_MEMORY:   clickMemory(memoryIdx, shortPress);break;
    case CMD_BLEMODE:  clickBleMode(bleModeMenuIdx, shortPress);break;
    case CMD_WIFIMODE: clickWiFiMode(wifiModeIdx, shortPress);break;
    case CMD_OFFTIMER:
      if(shortPress)
      {
        offTimerMinutes = 0;
        offTimerRestart();
        prefsRequestSave(SAVE_SETTINGS);
      }
      else currentCmd = CMD_NONE;
      break;
    case CMD_VOLUME:   clickVolume(shortPress);break;
    case CMD_AVC:      clickAvc(shortPress);break;
    case CMD_SQUELCH:  clickSquelch(shortPress);break;
    case CMD_SEEK:     clickSeek(shortPress);break;
    case CMD_SCAN:     clickScan(shortPress);break;
    case CMD_FREQ:     return(clickFreq(shortPress));
    case CMD_DATETIME: clickDateTime(shortPress);break;
    case CMD_LOGGER:
      // "Clear log" acts on a click; the intervals apply as soon as they are chosen
      if(loggerIdx == LOG_CLEAR)
      {
        loggerClear();
        loggerIdx = 0;
        prefsRequestSave(SAVE_SETTINGS);
        statusShow("Signal log cleared");
      }
      currentCmd = CMD_NONE;
      break;
    default:           return(false);
  }

  // Encoder input handled
  return(true);
}

//
// Selecting given band
//

// Band plan segment of the last tuned frequency (for automatic sideband)
static const BandPlanSegment *bandPlanLastSeg = nullptr;

// RESONIK R4: treat the next band plan check as tuning in from outside
// (a frequency typed on the Web Control page)
void bandPlanForget() { bandPlanLastSeg = nullptr; }

void selectBand(uint8_t idx, bool drawLoadingPatch)
{
  // RESONIK R4: SSB to SSB (any band, LSB/USB/CW) without the full setup
  // and without the 2 x 50 ms of the hardware mute; the chip mute is enough
  diagStep(10);
  uint8_t newIdx = min(idx, LAST_ITEM(bands));
  uint8_t newMode = bands[newIdx].bandMode;
  bool ssbNow = currentMode == LSB || currentMode == USB || currentMode == CW;
  bool ssbNext = newMode == LSB || newMode == USB || newMode == CW;
  // R7: not when another DSP patch must be loaded (decoder pages, a new
  // patch set chosen in SSB): that needs the full setup below
  if(ssbNow && ssbNext && !dspPatchNeedsLoad(newMode))
  {
    bool audible = !muteOn(MUTE_TEMP, 2);
    if(audible) rx.setAudioMute(true);
    uint8_t oldIdx = bandIdx, oldMode = currentMode;
    bandIdx = newIdx;
    currentMode = newMode;
    if(useBandFast(&bands[bandIdx]))
    {
      setBandwidth();
      clearStationInfo();
      identifyFrequency(currentFrequency);
      resetFreqInputPos();
      if(audible) rx.setAudioMute(false);
      bandPlanLastSeg = bandPlanFindArea(currentFrequency, bandPlanArea);
      diagStep(11);
      return;
    }
    // Not possible: back to the full setup below
    bandIdx = oldIdx;
    currentMode = oldMode;
    if(audible) rx.setAudioMute(false);
  }

  diagStep(12);
  // Silence clicks during reconfiguration using the configured hardware mute method.
  // https://github.com/esp32-si4732/ats-mini/discussions/103
  muteOn(MUTE_TEMP, true);

  // Set band and mode
  bandIdx = newIdx;
  currentMode = bands[bandIdx].bandMode;

  // Load the selected DSP patch as needed
  loadDSPPatch(getCurrentBandwidth()->idx, drawLoadingPatch);

  // Switch radio to the selected band
  useBand(&bands[bandIdx]);

  // Set bandwidth for the current mode
  setBandwidth();

  // Clear current station info (RDS/CB)
  clearStationInfo();

  // Check for named frequencies
  identifyFrequency(currentFrequency);

  // Set default digit position based on the current step
  resetFreqInputPos();

  muteOn(MUTE_TEMP, false);

  // Band plan: entering a phone segment is measured from here
  bandPlanLastSeg = bandPlanFindArea(currentFrequency, bandPlanArea);
  diagStep(13);
}

//
// Draw functions
//

static void drawCommon(const char *title, int x, int y, int sx, bool cursor = false)
{
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_hdr);
  spr.fillRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.menu_bg);
  spr.drawRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.menu_border);

  spr.drawString(title, 40+x+(sx/2), 12+y, FONT_SMALL);
  spr.drawLine(1+x, 23+y, 76+sx, 23+y, TH.menu_border);

  spr.setFont(FONT_DEFAULT);
  spr.setTextColor(TH.menu_item);
  if(cursor)
    spr.fillRoundRect(6+x, 24+y+(2*16), 66+sx, 16, 2, TH.menu_hl_bg);
}

static void drawMenu(int x, int y, int sx)
{
  spr.setTextDatum(MC_DATUM);

  spr.fillRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.menu_bg);
  spr.drawRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.menu_border);
  spr.setTextColor(TH.menu_hdr);

  // Top level: the six groups; inside a group: its items (title = group)
  int count = classicCount();
  int pos = classicSel < count ? classicSel : 0;
  spr.drawString(classicCat < 0 ? "Menu" : tileCategories[classicCat].label, 40+x+(sx/2), 12+y, FONT_SMALL);
  spr.drawLine(1+x, 23+y, 76+sx, 23+y, TH.menu_border);

  spr.setFont(FONT_DEFAULT);
  spr.setTextColor(TH.menu_item);
  spr.fillRoundRect(6+x, 24+y+(2*16), 66+sx, 16, 2, TH.menu_hl_bg);

  for(int i=-2 ; i<3 ; i++)
  {
    // Short lists (a group of three) do not repeat
    if(count < 5 && (pos+i < 0 || pos+i >= count)) continue;
    const char *label = classicLabel((pos+count+i)%count);
    if(i==0) {
      drawZoomedMenu(label);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }
    spr.setTextDatum(MC_DATUM);
    spr.drawString(label, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawSettings(int x, int y, int sx)
{
  spr.setTextDatum(MC_DATUM);

  spr.fillRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.menu_bg);
  spr.drawRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.menu_border);
  spr.setTextColor(TH.menu_hdr);
  classicOrderInit();
  int count = ITEM_COUNT(settings);
  int pos = classicPos(classicSetOrder, count, settingsIdx);
  spr.drawString(tileCategories[classicSetCat[pos]].label, 40+x+(sx/2), 12+y, FONT_SMALL);
  spr.drawLine(1+x, 23+y, 76+sx, 23+y, TH.menu_border);

  spr.setFont(FONT_DEFAULT);
  spr.setTextColor(TH.menu_item);
  spr.fillRoundRect(6+x, 24+y+(2*16), 66+sx, 16, 2, TH.menu_hl_bg);

  for(int i=-2 ; i<3 ; i++)
  {
    const char *label = settings[classicSetOrder[(pos+count+i)%count]];
    if(i==0) {
      drawZoomedMenu(label);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(label, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawMode(int x, int y, int sx)
{
  drawCommon(menu[MENU_MODE], x, y, sx, true);

  // FM cannot be chosen on AM/SW bands, so the list cycles through the others
  static const uint8_t amModes[] = { LSB, USB, AM, CW };
  int count = ITEM_COUNT(amModes);
  int pos = 0;
  for(int j=0 ; j<count ; j++) if(amModes[j]==currentMode) pos = j;

  for(int i=-2 ; i<3 ; i++)
  {
    const char *label = currentMode==FM ? (i==0 ? bandModeDesc[FM] : nullptr)
                                        : bandModeDesc[amModes[(pos+count+i)%count]];
    if(i==0) {
      drawZoomedMenu(label);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    if(label) spr.drawString(label, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawStep(int x, int y, int sx)
{
  int count = getLastStep(currentMode) + 1;
  int idx   = bands[bandIdx].currentStepIdx + count;

  drawCommon(menu[MENU_STEP], x, y, sx, true);

  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(steps[currentMode][abs((idx+i)%count)].desc);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(steps[currentMode][abs((idx+i)%count)].desc, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawSeek(int x, int y, int sx)
{
  drawCommon(menu[MENU_SEEK], x, y, sx);
  spr.fillArc(40+x+(sx/2), 66+y, 30, 27, 135, 270, TH.menu_param);
  spr.fillTriangle(40+x+(sx/2)-5, 66+y-32, 40+x+(sx/2)+5, 66+y-27, 40+x+(sx/2)-5, 66+y-22, TH.menu_param);
  spr.fillArc(40+x+(sx/2), 66+y, 30, 27, 315, 450, TH.menu_param);
  spr.fillTriangle(40+x+(sx/2)+5, 66+y+32, 40+x+(sx/2)-5, 66+y+27, 40+x+(sx/2)+5, 66+y+22, TH.menu_param);

  if(seekMode()==SEEK_SCHEDULE)
  {
    spr.drawCircle(40+x+(sx/2), 66+y, 10, TH.menu_param);
    spr.drawLine(40+x+(sx/2), 66+y, 40+x+(sx/2), 66+y-7, TH.menu_param);
    spr.drawLine(40+x+(sx/2), 66+y, 40+x+(sx/2)+4, 66+y+4, TH.menu_param);
  }
}

static void drawScan(int x, int y, int sx)
{
  drawCommon(menu[MENU_SCAN], x, y, sx);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.scan_rssi);
  spr.drawString("S", 40+x+(sx/2)-30, 66+y+30, FONT_SMALL);
  spr.setTextColor(TH.scan_snr);
  spr.drawString("N", 40+x+(sx/2)+30, 66+y+30, FONT_SMALL);

  spr.fillArc(40+x+(sx/2), 66+y, 30, 27, 135, 270, TH.menu_param);
  spr.fillTriangle(40+x+(sx/2)-5, 66+y-32, 40+x+(sx/2)+5, 66+y-27, 40+x+(sx/2)-5, 66+y-22, TH.menu_param);
  spr.fillArc(40+x+(sx/2), 66+y, 30, 27, 315, 450, TH.menu_param);
  spr.fillTriangle(40+x+(sx/2)+5, 66+y+32, 40+x+(sx/2)-5, 66+y+27, 40+x+(sx/2)+5, 66+y+22, TH.menu_param);

  spr.drawLine(40+x+(sx/2)-17, 66+y+5, 40+x+(sx/2)-4, 66+y+5, TH.menu_param);
  spr.drawLine(40+x+(sx/2)-4, 66+y+5, 40+x+(sx/2), 66+y-16+5, TH.menu_param);
  spr.drawLine(40+x+(sx/2), 66+y-16+5, 40+x+(sx/2)+4, 66+y+5, TH.menu_param);
  spr.drawLine(40+x+(sx/2)+4, 66+y+5, 40+x+(sx/2)+17, 66+y+5, TH.menu_param);
}

static void drawBand(int x, int y, int sx)
{
  drawCommon(menu[MENU_BAND], x, y, sx, true);

  int count = ITEM_COUNT(bands);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(bands[abs((bandIdx+count+i)%count)].bandName);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(bands[abs((bandIdx+count+i)%count)].bandName, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawBandwidth(int x, int y, int sx)
{
  int count = getLastBandwidth(currentMode) + 1;
  int idx   = bands[bandIdx].bandwidthIdx + count;

  drawCommon(menu[MENU_BW], x, y, sx, true);

  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(bandwidths[currentMode][abs((idx+i)%count)].desc);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(bandwidths[currentMode][abs((idx+i)%count)].desc, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawSleepMode(int x, int y, int sx)
{
  drawCommon(settings[MENU_SLEEPMODE], x, y, sx, true);

  int count = ITEM_COUNT(sleepModeDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(sleepModeDesc[abs((sleepModeIdx+count+i)%count)]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    // Short list: do not repeat (R4)
    if(count < 5 && (sleepModeIdx+i < 0 || sleepModeIdx+i >= count)) continue;

    spr.setTextDatum(MC_DATUM);
    spr.drawString(sleepModeDesc[abs((sleepModeIdx+count+i)%count)], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawUSBMode(int x, int y, int sx)
{
  drawCommon(settings[MENU_USBMODE], x, y, sx, true);

  int count = ITEM_COUNT(usbModeDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(usbModeDesc[abs((usbModeIdx+count+i)%count)]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    // Prevent repeats for short menus
    if (count < 5 && ((usbModeIdx+i) < 0 || (usbModeIdx+i) >= count)) {
      continue;
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(usbModeDesc[abs((usbModeIdx+count+i)%count)], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawTCPMode(int x, int y, int sx)
{
  drawCommon(settings[MENU_TCPMODE], x, y, sx, true);

  int count = ITEM_COUNT(tcpModeDesc);
  for(int i=0 ; i<count ; i++)
  {
    if(i == tcpModeIdx)
    {
      drawZoomedMenu(tcpModeDesc[i]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    }
    else
      spr.setTextColor(TH.menu_item);

    spr.setTextDatum(MC_DATUM);
    spr.drawString(tcpModeDesc[i], 40+x+(sx/2), 64+y+((i-tcpModeIdx)*16), FONT_SMALL);
  }
}

static void drawBleMode(int x, int y, int sx)
{
  drawCommon(settings[MENU_BLEMODE], x, y, sx, true);

  int count = ITEM_COUNT(bleModeDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(bleModeDesc[abs((bleModeMenuIdx+count+i)%count)]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    // Prevent repeats for short menus
    if (count < 5 && ((bleModeMenuIdx+i) < 0 || (bleModeMenuIdx+i) >= count)) {
      continue;
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(bleModeDesc[abs((bleModeMenuIdx+count+i)%count)], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawUpdateFW(int x, int y, int sx)
{
  drawCommon(settings[MENU_UPDATEFW], x, y, sx, true);

  for(int i=0 ; i<ITEM_COUNT(updateFwActions) ; i++)
  {
    if(i == updateFwIdx)
    {
      drawZoomedMenu(updateFwActions[i]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    }
    else
      spr.setTextColor(TH.menu_item);

    spr.setTextDatum(MC_DATUM);
    spr.drawString(updateFwActions[i], 40+x+(sx/2), 64+y+((i-updateFwIdx)*16), FONT_SMALL);
  }
}

static void drawWiFiMode(int x, int y, int sx)
{
  drawCommon(settings[MENU_WIFIMODE], x, y, sx, true);

  int count = ITEM_COUNT(wifiModeDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(wifiModeDesc[abs((wifiModeIdx+count+i)%count)]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(wifiModeDesc[abs((wifiModeIdx+count+i)%count)], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawTheme(int x, int y, int sx)
{
  drawCommon(settings[MENU_THEME], x, y, sx, true);

  int count = getTotalThemes();
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(theme[abs((themeIdx+count+i)%count)].name);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(theme[abs((themeIdx+count+i)%count)].name, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawUILayout(int x, int y, int sx)
{
  drawCommon(settings[MENU_UI], x, y, sx, true);

  int count = ITEM_COUNT(uiLayoutDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(uiLayoutDesc[abs((uiLayoutIdx+count+i)%count)]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    // Prevent repeats for short menus
    if (count < 5 && ((uiLayoutIdx+i) < 0 || (uiLayoutIdx+i) >= count)) {
      continue;
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(uiLayoutDesc[abs((uiLayoutIdx+count+i)%count)], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

// Generic option list, as drawUILayout() (RESONIK settings)
static void drawOptionList(const char *title, const char *const *labels, int count, int idx, int x, int y, int sx)
{
  drawCommon(title, x, y, sx, true);

  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(labels[abs((idx+count+i)%count)]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    // Prevent repeats for short menus
    if(count < 5 && ((idx+i) < 0 || (idx+i) >= count)) continue;

    spr.setTextDatum(MC_DATUM);
    spr.drawString(labels[abs((idx+count+i)%count)], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawRDSMode(int x, int y, int sx)
{
  drawCommon(settings[MENU_RDS], x, y, sx, true);

  int count = ITEM_COUNT(rdsMode);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(rdsMode[abs((rdsModeIdx+count+i)%count)].desc);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(rdsMode[abs((rdsModeIdx+count+i)%count)].desc, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawUTCOffset(int x, int y, int sx)
{
  drawCommon(settings[MENU_UTCOFFSET], x, y, sx, true);

  int count = ITEM_COUNT(timeZones);
  uint8_t idx = utcOffsetIdx;

  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0)
    {
      drawZoomedMenu(timeZones[abs((idx+count+i)%count)].desc);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    }
    else
    {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(timeZones[abs((idx+count+i)%count)].desc, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawDateTimeHighlight(const char *text, uint8_t start, uint8_t length, int x, int y)
{
  char prefix[11];
  char value[5];
  snprintf(prefix, sizeof(prefix), "%.*s", start, text);
  snprintf(value, sizeof(value), "%.*s", length, text + start);

  int left = x - spr.textWidth(text, FONT_SMALL) / 2;
  int valueX = left + spr.textWidth(prefix, FONT_SMALL);
  int valueWidth = spr.textWidth(value, FONT_SMALL);

  spr.fillRoundRect(valueX - 1, y - 8, valueWidth + 2, 16, 2, TH.menu_hl_bg);
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
  spr.drawString(value, valueX, y, FONT_SMALL);
}

static void drawDateTime(int x, int y, int sx)
{
  static const uint8_t starts[] = { 0, 5, 8, 0, 3, 6 };
  static const uint8_t lengths[] = { 4, 2, 2, 2, 2, 2 };
  char date[16];
  char time[16];

  if(!dateTimeEdited) dateTimeRefresh();

  snprintf(date, sizeof(date), "%04u-%02u-%02u",
    (unsigned)dateTimeYear, (unsigned)dateTimeMonth, (unsigned)dateTimeDay);
  snprintf(time, sizeof(time), "%02u:%02u:%02u",
    (unsigned)dateTimeHour, (unsigned)dateTimeMinute, (unsigned)dateTimeSecond);

  drawCommon(settings[MENU_DATETIME], x, y, sx);
  drawZoomedMenu(settings[MENU_DATETIME]);

  int center = 40 + x + sx / 2;
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_item);
  spr.drawString(date, center, 41 + y, FONT_SMALL);
  spr.drawString(time, center, 64 + y, FONT_SMALL);
  spr.drawString("(UTC)", center, 91 + y, FONT_SMALL);

  drawDateTimeHighlight(
    dateTimeField <= DATETIME_DAY ? date : time,
    starts[dateTimeField], lengths[dateTimeField], center,
    (dateTimeField <= DATETIME_DAY ? 41 : 64) + y
  );
}

static void drawMemory(int x, int y, int sx)
{
  char label_memory[16];
  sprintf(label_memory, "%s %2.2d", menu[MENU_MEMORY], memoryIdx + 1);
  drawCommon(label_memory, x, y, sx, true);

  int count = getTotalMemories();
  for(int i=-2 ; i<3 ; i++)
  {
    int j = abs((memoryIdx+count+i)%count);
    const Memory memory = getMemory(j);
    char buf[16];
    const char *text = buf;

    if(!memory.freq)
      text = "- - -";
    else if(memory.name[0])
      text = memory.name;
    else if(memory.mode==FM)
      sprintf(buf, "%3.2f %s", memory.freq / 1000000.0, bandModeDesc[memory.mode]);
    else
      sprintf(buf, "%5lu %s", memory.freq / 1000, bandModeDesc[memory.mode]);

    if(i==0) {
      drawZoomedMenu(text);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(text, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawVolume(int x, int y, int sx)
{
  drawCommon(menu[MENU_VOLUME], x, y, sx);
  drawZoomedMenu(menu[MENU_VOLUME]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  spr.drawNumber(volume, 40+x+(sx/2), 66+y, FONT_DIGITS);

  if(muteOn(MUTE_MAIN))
  {
    for(int i=-3; i<4; i++)
    {
      spr.drawLine(40+x+(sx/2) + 30 + i, 66 + y - 30 + i, 40+x+(sx/2) - 30 + i, 66 + y + 30 + i, TH.menu_param);
    }
  }
}

static void drawAgc(int x, int y, int sx)
{
  drawCommon(menu[MENU_AGC_ATT], x, y, sx);
  drawZoomedMenu(menu[MENU_AGC_ATT]);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_param);

  // G8PTN: Read back value is not used
  // rx.getAutomaticGainControl();
  if(!agcNdx && !agcIdx)
  {
    spr.setFont(&lgfx::fonts::Orbitron_Light_24);
    spr.drawString("AGC", 40+x+(sx/2), 48+y);
    spr.drawString("On", 40+x+(sx/2), 72+y);
    spr.setFont(FONT_DEFAULT);
  }
  else
  {
    char text[16];
    sprintf(text, "%2.2d", agcNdx);
    spr.drawString(text, 40+x+(sx/2), 60+y, FONT_DIGITS);
  }
}

static void drawSquelch(int x, int y, int sx)
{
  drawCommon(menu[MENU_SQUELCH], x, y, sx);
  drawZoomedMenu(menu[MENU_SQUELCH]);
  spr.setTextDatum(MC_DATUM);

  uint8_t squelchValue = currentSquelch[currentMode] & 0x7f;
  bool squelchParam = currentSquelch[currentMode] & 0x80;
  if(squelchValue)
  {
    spr.drawNumber(squelchValue, 40+x+(sx/2), 60+y, FONT_LARGE);
    spr.drawString(squelchParam? "dB":"dBuV", 40+x+(sx/2), 90+y, FONT_LARGE);
  }
  else
  {
    spr.drawString("Off", 40+x+(sx/2), 60+y, FONT_LARGE);
    spr.drawString(squelchParam? "(snr)":"(rssi)", 40+x+(sx/2), 90+y, FONT_LARGE);
  }
}

static void drawSoftMuteMaxAtt(int x, int y, int sx)
{
  drawCommon(menu[MENU_SOFTMUTE], x, y, sx);
  drawZoomedMenu(menu[MENU_SOFTMUTE]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  spr.drawString("Max Attn", 40+x+(sx/2), 32+y, FONT_SMALL);
  spr.drawNumber(softMuteMaxAttIdx, 40+x+(sx/2), 60+y, FONT_LARGE);
  spr.drawString("dB", 40+x+(sx/2), 90+y, FONT_LARGE);
}

static void drawCal(int x, int y, int sx)
{
  drawCommon(settings[MENU_CALIBRATION], x, y, sx);
  drawZoomedMenu(settings[MENU_CALIBRATION]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  if (currentMode == USB || currentMode == CW)
  {
    spr.drawString("USB", 40+x+(sx/2), 35+y, FONT_SMALL);
    spr.drawNumber(getCurrentBand()->usbCal, 40+x+(sx/2), 65+y, FONT_LARGE);
  }
  else if (currentMode == LSB)
  {
    spr.drawString("LSB", 40+x+(sx/2), 35+y, FONT_SMALL);
    spr.drawNumber(getCurrentBand()->lsbCal, 40+x+(sx/2), 65+y, FONT_LARGE);
  }
  else
    spr.drawNumber(0, 40+x+(sx/2), 65+y, FONT_LARGE);  // Display zero or nothing for other modes

  spr.drawString("Hz", 40+x+(sx/2), 95+y, FONT_LARGE);
}

static void drawAvc(int x, int y, int sx)
{
  drawCommon(menu[MENU_AVC], x, y, sx);
  drawZoomedMenu(menu[MENU_AVC]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  if(isSSB() && ssbAvcHold)
  {
    spr.drawString("Hold", 40+x+(sx/2), 60+y, FONT_LARGE);
    return;
  }
  spr.drawString("Max Gain", 40+x+(sx/2), 32+y, FONT_SMALL);

  // Only show AVC for AM and SSB modes
  if(currentMode!=FM)
  {
    int currentAvc = isSSB()? SsbAvcIdx : AmAvcIdx;
    spr.drawNumber(currentAvc, 40+x+(sx/2), 60+y, FONT_LARGE);
    spr.drawString("dB", 40+x+(sx/2), 90+y, FONT_LARGE);
  }
}

static void drawFmRegion(int x, int y, int sx)
{
  drawCommon(settings[MENU_FM_REGION], x, y, sx, true);

  int count = ITEM_COUNT(fmRegions);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(fmRegions[abs((FmRegionIdx+count+i)%count)].desc);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    // Prevent repeats for short menus
    if (count < 5 && ((FmRegionIdx+i) < 0 || (FmRegionIdx+i) >= count)) {
      continue;
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(fmRegions[abs((FmRegionIdx+count+i)%count)].desc, 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawFmStereo(int x, int y, int sx)
{
  drawCommon(settings[MENU_FM_STEREO], x, y, sx, true);

  int count = ITEM_COUNT(fmStereoDesc);
  for(int i=-2 ; i<3 ; i++)
  {
    if(i==0) {
      drawZoomedMenu(fmStereoDesc[abs((fmStereoIdx+count+i)%count)]);
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    } else {
      spr.setTextColor(TH.menu_item);
    }

    // Prevent repeats for short menus
    if (count < 5 && ((fmStereoIdx+i) < 0 || (fmStereoIdx+i) >= count)) {
      continue;
    }

    spr.setTextDatum(MC_DATUM);
    spr.drawString(fmStereoDesc[abs((fmStereoIdx+count+i)%count)], 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawDspPatches(int x, int y, int sx)
{
  drawCommon(settings[MENU_DSP_PATCHES], x, y, sx, true);
  uint8_t slots[PATCH_SET_COUNT + 1], selected;
  uint8_t count = dspPatchSlots(slots, selected);
  for(int i = -2; i < 3; i++)
  {
    int item = selected + i;
    if(item < 0 || item >= count) continue;
    uint8_t slot = slots[item];
    if(i == 0)
    {
      drawZoomedMenu(patchSetName(slot));
      spr.setTextColor(TH.menu_hl_text, TH.menu_hl_bg);
    }
    else spr.setTextColor(TH.menu_item);
    spr.setTextDatum(MC_DATUM);
    spr.drawString(patchSetName(slot), 40+x+(sx/2), 64+y+(i*16), FONT_SMALL);
  }
}

static void drawBrt(int x, int y, int sx)
{
  drawCommon(settings[MENU_BRIGHTNESS], x, y, sx);
  drawZoomedMenu(settings[MENU_BRIGHTNESS]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  spr.drawNumber(currentBrt, 40+x+(sx/2), 60+y, FONT_LARGE);
}

static void drawOffTimer(int x, int y, int sx)
{
  drawCommon(settings[MENU_OFFTIMER], x, y, sx);
  drawZoomedMenu(settings[MENU_OFFTIMER]);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_param);
  uint16_t minutes = offTimerMinutes;
  char text[16];
  if(minutes) snprintf(text, sizeof(text), "%u", minutes);
  else strlcpy(text, "Off", sizeof(text));
  spr.drawString(text, 40+x+(sx/2), 60+y, FONT_LARGE);
  if(minutes) spr.drawString("min", 40+x+(sx/2), 88+y, FONT_SMALL);
}

static void drawSleep(int x, int y, int sx)
{
  drawCommon(settings[MENU_SLEEP], x, y, sx);
  drawZoomedMenu(settings[MENU_SLEEP]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  if(currentSleep)
  {
    spr.drawNumber(currentSleep, 40+x+(sx/2), 60+y, FONT_LARGE);
    spr.drawString("sec", 40+x+(sx/2), 88+y, FONT_SMALL);
  }
  else
    spr.drawString("Off", 40+x+(sx/2), 60+y, FONT_LARGE);
}

static void drawZoom(int x, int y, int sx)
{
  drawCommon(settings[MENU_ZOOM], x, y, sx);
  drawZoomedMenu(settings[MENU_ZOOM]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  spr.drawString(zoomMenu ? "On" : "Off", 40+x+(sx/2), 60+y, FONT_LARGE);
}

static void drawAntennaCapacitor(int x, int y, int sx)
{
  drawCommon(settings[MENU_ANTCAP], x, y, sx);
  drawZoomedMenu(settings[MENU_ANTCAP]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  spr.drawString(autoAntennaCapacitor ? "On" : "Off", 40+x+(sx/2), 60+y, FONT_LARGE);
}

static void drawEncoderAcceleration(int x, int y, int sx)
{
  drawCommon(settings[MENU_ENC_ACCEL], x, y, sx);
  drawZoomedMenu(settings[MENU_ENC_ACCEL]);
  spr.setTextDatum(MC_DATUM);

  spr.setTextColor(TH.menu_param);
  spr.drawString(encoderAcceleration ? "On" : "Off", 40+x+(sx/2), 60+y, FONT_LARGE);
}

static void drawScrollDir(int x, int y, int sx)
{
  drawCommon(settings[MENU_SCROLL], x, y, sx);
  drawZoomedMenu(settings[MENU_SCROLL]);

  spr.fillRect(37+x+(sx/2), 45+y, 5, 40, TH.menu_param);
  if(scrollDirection>0)
    spr.fillTriangle(39+x+(sx/2)-5, 45+y, 39+x+(sx/2)+5, 45+y, 39+x+(sx/2), 45+y-5, TH.menu_param);
  else
    spr.fillTriangle(39+x+(sx/2)-5, 85+y, 39+x+(sx/2)+5, 85+y, 39+x+(sx/2), 85+y+5, TH.menu_param);
}

static void drawInfo(int x, int y, int sx)
{
  char text[16];

  // Info box
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(TH.box_text);
  spr.fillRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.box_bg);
  spr.drawRoundRect(1+x, 1+y, 76+sx, 110, 4, TH.box_border);

  spr.drawString("Step:", 6+x, 64+y+(-3*16), FONT_SMALL);
  spr.drawString(getCurrentStep()->desc, 48+x, 64+y+(-3*16), FONT_SMALL);

  spr.drawString("BW:", 6+x, 64+y+(-2*16), FONT_SMALL);
  spr.drawString(getCurrentBandwidth()->desc, 48+x, 64+y+(-2*16), FONT_SMALL);

  if(autoAttLevel && !agcIdx)
  {
    // Automatic attenuation active: "A" marks it as automatic
    sprintf(text, "A%2.2d", autoAttLevel);
    spr.drawString("Att:", 6+x, 64+y+(-1*16), FONT_SMALL);
    spr.drawString(text, 48+x, 64+y+(-1*16), FONT_SMALL);
  }
  else if(!agcNdx && !agcIdx)
  {
    spr.drawString("AGC:", 6+x, 64+y+(-1*16), FONT_SMALL);
    spr.drawString("On", 48+x, 64+y+(-1*16), FONT_SMALL);
  }
  else
  {
    sprintf(text, "%2.2d", agcNdx);
    spr.drawString("Att:", 6+x, 64+y+(-1*16), FONT_SMALL);
    spr.drawString(text, 48+x, 64+y+(-1*16), FONT_SMALL);
  }

  spr.drawString("Vol:", 6+x, 64+y+(0*16), FONT_SMALL);
  if(muteOn(MUTE_MAIN) || muteOn(MUTE_SQUELCH))
  {
    spr.setTextColor(TH.box_off_text, TH.box_off_bg);
    sprintf(text, muteOn(MUTE_MAIN) ? "Muted" : "%d/sq", volume);
    spr.drawString(text, 48+x, 64+y+(0*16), FONT_SMALL);
    spr.setTextColor(TH.box_text);
  }
  else
  {
    spr.setTextColor(TH.box_text);
    spr.drawNumber(volume, 48+x, 64+y+(0*16), FONT_SMALL);
  }

  // Draw RDS PI code, if present
  uint16_t piCode = getRdsPiCode();
  if(piCode && currentMode == FM)
  {
    sprintf(text, "%04X", piCode);
    spr.drawString("PI:", 6+x, 64+y + (1*16), FONT_SMALL);
    spr.drawString(text, 48+x, 64+y + (1*16), FONT_SMALL);
  }
  else
  {
    spr.drawString("AVC:", 6+x, 64+y + (1*16), FONT_SMALL);

    if(currentMode==FM)
      sprintf(text, "n/a");
    else if(isSSB() && ssbAvcHold)
      sprintf(text, "Hold");
    else if(isSSB())
      sprintf(text, "%2.2ddB", SsbAvcIdx);
    else
      sprintf(text, "%2.2ddB", AmAvcIdx);

    spr.drawString(text, 48+x, 64+y + (1*16), FONT_SMALL);
  }

  // Alternate the Off Timer countdown with the current date and time.
  // RESONIK dual clock: with a local zone other than UTC, every other
  // refresh shows UTC time (for schedules and logs) instead of local time.
  const char *clock = clockGet();
  uint16_t minutes = offTimerRemainingMinutes();
  uint32_t phase = millis() / BACKGROUND_REFRESH_TIME;
  bool showUtc = clock && getCurrentUTCOffset() && (minutes ? phase % 3 == 2 : phase % 2);
  if(minutes && (!clock || phase % 3 == 1))
  {
    snprintf(text, sizeof(text), "%02u:%02u", minutes / 60, minutes % 60);
    spr.drawString("Zzz:", 6+x, 64+y+(2*16), FONT_SMALL);
    spr.drawString(text, 48+x, 64+y+(2*16), FONT_SMALL);
  }
  else if(showUtc)
  {
    uint8_t hours, mins;
    if(clockGetHM(&hours, &mins))
    {
      snprintf(text, sizeof(text), "%02u:%02u", hours, mins);
      spr.drawString("UTC:", 6+x, 64+y+(2*16), FONT_SMALL);
      spr.drawString(text, 48+x, 64+y+(2*16), FONT_SMALL);
    }
  }
  else if(clock)
  {
    uint16_t year;
    uint8_t month, day, weekday;
    char date[6];
    const char *label = "Time:";

    if(clockGetDate(&year, &month, &day, &weekday))
    {
      if(month > 12 || day > 31) return;
      sprintf(date, "%02d.%02d", month, day);
      label = date;
    }

    spr.drawString(label, 6+x, 64+y+(2*16), FONT_SMALL);
    spr.drawString(clock, 48+x, 64+y+(2*16), FONT_SMALL);
  }
  else
  {
    // No time yet: say so, instead of an empty line (Wi-Fi Sync, RDS or Date/Time sets it)
    spr.drawString("Time:", 6+x, 64+y+(2*16), FONT_SMALL);
    spr.setTextColor(TH.box_off_text, TH.box_off_bg);
    spr.drawString("--:--", 48+x, 64+y+(2*16), FONT_SMALL);
    spr.setTextColor(TH.box_text);
  }
}

//
// Draw side bar (menu or information)
//
void drawSideBar(uint16_t cmd, int x, int y, int sx)
{
  if(sleepOn()) return;

  switch(cmd)
  {
    case CMD_MENU:       drawMenu(x, y, sx);       break;
    case CMD_SETTINGS:   drawSettings(x, y, sx);   break;
    case CMD_MODE:       drawMode(x, y, sx);       break;
    case CMD_STEP:       drawStep(x, y, sx);       break;
    case CMD_SEEK:       drawSeek(x, y, sx);       break;
    case CMD_SCAN:       drawScan(x, y, sx);       break;
    case CMD_BAND:       drawBand(x, y, sx);       break;
    case CMD_BANDWIDTH:  drawBandwidth(x, y, sx);  break;
    case CMD_THEME:      drawTheme(x, y, sx);      break;
    case CMD_UI:         drawUILayout(x, y, sx);   break;
    case CMD_BANDPLAN:   drawOptionList(settings[MENU_BANDPLAN], bandPlanDesc, ITEM_COUNT(bandPlanDesc), bandPlanIdx, x, y, sx); break;
    case CMD_AUTOATT:    drawOptionList(settings[MENU_AUTOATT], autoAttDesc, ITEM_COUNT(autoAttDesc), autoAttIdx, x, y, sx); break;
    case CMD_MENUSTYLE:  drawOptionList(settings[MENU_MENUSTYLE], menuStyleDesc, ITEM_COUNT(menuStyleDesc), menuStyleIdx, x, y, sx); break;
    case CMD_LOGGER:     drawOptionList(settings[MENU_LOGGER], loggerDesc, 5, loggerIdx, x, y, sx); break;
    case CMD_CWSTRIP:    drawOptionList(settings[MENU_CWSTRIP], cwStripDesc, 2, cwStripIdx, x, y, sx); break;
    case CMD_UPDSET:     drawOptionList(settings[MENU_UPDNOTICE], updNoticeDesc, 2, updNoticeIdx, x, y, sx); break;
    case CMD_BATTDISP:   drawOptionList(settings[MENU_BATTDISP], battDispDesc, 4, battDispIdx, x, y, sx); break;
    case CMD_DECAUDIO:   drawOptionList(settings[MENU_DECAUDIO], decAudioDesc, 2, decAudioIdx, x, y, sx); break;
    case CMD_AMP_CLASS:  drawOptionList(settings[MENU_AMP_CLASS], ampClassDesc, 2, ampClassD ? 1 : 0, x, y, sx); break;
    case CMD_FT8HOP:     drawOptionList(settings[MENU_FT8HOP], ft8HopDesc, 2, ft8HopIdx, x, y, sx); break;
    case CMD_PSKREP:     drawOptionList(settings[MENU_PSKREP], pskRepDesc, 3, pskRepIdx, x, y, sx); break;
    case CMD_WSPRNET:    drawOptionList(settings[MENU_WSPRNET], wsprNetDesc, 3, wsprNetIdx, x, y, sx); break;
    case CMD_BPAREA:     drawOptionList(settings[MENU_BPAREA], bandPlanAreaDesc, BP_AREA_COUNT, bandPlanArea, x, y, sx); break;
    case CMD_KNOB:       drawOptionList(settings[MENU_KNOB], knobDesc, 2, encoderHalfStep ? 1 : 0, x, y, sx); break;
    case CMD_FREQLOCK:   drawOptionList(settings[MENU_FREQLOCK], freqLockDesc, 2, freqLock, x, y, sx); break;
    case CMD_WIFIPOWER:  drawOptionList("Wi-Fi Power", wifiPowerDesc, wifiPowerCount, wifiPowerIndex(), x, y, sx); break;
    case CMD_BLEPOWER:   drawOptionList(settings[MENU_BLEPOWER], blePowerDesc, blePowerCount, blePowerIndex(), x, y, sx); break;
    case CMD_PERF:       drawOptionList(settings[MENU_PERF], perfDesc, 3, perfIdx, x, y, sx); break;
    case CMD_BEACON:     drawOptionList(menu[MENU_BEACONS], beaconMenuLabels, BEACON_MENU_COUNT, beaconMenuIdx(), x, y, sx); break;
    case CMD_VOLUME:     drawVolume(x, y, sx);     break;
    case CMD_AGC:        drawAgc(x, y, sx);        break;
    case CMD_SOFTMUTE:   drawSoftMuteMaxAtt(x, y, sx);break;
    case CMD_CAL:        drawCal(x, y, sx);        break;
    case CMD_AVC:        drawAvc(x, y, sx);        break;
    case CMD_FM_REGION:  drawFmRegion(x, y, sx);   break;
    case CMD_FM_STEREO:  drawFmStereo(x, y, sx);   break;
    case CMD_ANTCAP:     drawAntennaCapacitor(x, y, sx);break;
    case CMD_DSP_PATCHES: drawDspPatches(x, y, sx); break;
    case CMD_BRT:        drawBrt(x, y, sx);        break;
    case CMD_RDS:        drawRDSMode(x, y, sx);    break;
    case CMD_MEMORY:     drawMemory(x, y, sx);     break;
    case CMD_OFFTIMER:   drawOffTimer(x, y, sx);   break;
    case CMD_SLEEP:      drawSleep(x, y, sx);      break;
    case CMD_SLEEPMODE:  drawSleepMode(x, y, sx);  break;
    case CMD_USBMODE:    drawUSBMode(x, y, sx);    break;
    case CMD_TCPMODE:    drawTCPMode(x, y, sx);    break;
    case CMD_BLEMODE:    drawBleMode(x, y, sx);    break;
    case CMD_WIFIMODE:   drawWiFiMode(x, y, sx);   break;
    case CMD_UPDATEFW:   drawUpdateFW(x, y, sx);   break;
    case CMD_ZOOM:       drawZoom(x, y, sx);       break;
    case CMD_ENC_ACCEL:  drawEncoderAcceleration(x, y, sx);break;
    case CMD_SCROLL:     drawScrollDir(x, y, sx);  break;
    case CMD_UTCOFFSET:  drawUTCOffset(x, y, sx);  break;
    case CMD_DATETIME:   drawDateTime(x, y, sx);   break;
    case CMD_SQUELCH:    drawSquelch(x, y, sx);    break;
    default:             drawInfo(x, y, sx);       break;
  }
}

//
// Band plan: automatic setup (RESONIK). With Band Plan set to Auto, tuning
// into a segment of an amateur band sets the radio up for it: CW parts get
// CW with the 0.5k filter and 100 Hz steps, digital parts USB 3.0k, beacons
// CW 1.0k, phone parts LSB below 10 MHz or USB above with 2.2k and 1 kHz
// steps. Only on entering a segment, so a choice made by hand inside it
// sticks. AM and FM listening is left alone. Returns true if anything changed.
//
static int bandwidthIndexOf(const char *desc)
{
  for(int i = 0 ; i <= getLastBandwidth(LSB) ; i++) if(!strcmp(bandwidths[LSB][i].desc, desc)) return(i);
  return(-1);
}

// R6: the short-wave broadcast bands (kHz) next to and between the amateur
// bands: leaving an amateur segment into one of them in SSB or CW gives AM
// (Mohammad, 2 Dec: 40 m tuned up into the 41 m broadcasters stayed in LSB)
static bool inBroadcastBand(uint32_t hz)
{
  static const uint16_t r[][2] =
  {
    { 2300, 2495 }, { 3200, 3400 }, { 3900, 4000 }, { 4750, 5060 }, { 5900, 6200 },
    { 7200, 7450 }, { 9400, 9900 }, { 11600, 12100 }, { 13570, 13870 }, { 15100, 15800 },
    { 17480, 17900 }, { 18900, 19020 }, { 21450, 21850 }, { 25670, 26100 },
  };
  uint32_t k = hz / 1000;
  for(unsigned i = 0 ; i < sizeof(r) / sizeof(r[0]) ; i++) if(k >= r[i][0] && k < r[i][1]) return(true);
  return(false);
}

bool bandPlanAutoSideband()
{
  const BandPlanSegment *seg = bandPlanFindArea(currentFrequency, bandPlanArea);
  // R6: with All regions, a part that is amateur only in Region 2 or 3 but
  // broadcast in Region 1 (7.200-7.300 MHz) counts as broadcast for Auto, so
  // the broadcasters there come in AM (Mohammad, 2 Dec: 7220 stayed in LSB)
  if(seg && bandPlanArea == BP_AREA_ALL && inBroadcastBand(currentFrequency) && !bandPlanFindArea(currentFrequency, BP_AREA_R1))
    seg = nullptr;
  bool entered = seg && seg != bandPlanLastSeg;
  bool left = !seg && bandPlanLastSeg;
  // Came in from outside the amateur bands (AM is switched only then)
  bool fromOutside = entered && !bandPlanLastSeg;
  bandPlanLastSeg = seg;

  // R5: the Digital page needs USB with its filter wherever it is tuned:
  // turning into a CW or phone segment must not change the mode under it
  if(currentCmd == CMD_DIGI) return(false);
  // R6: out of the amateur band into the broadcasters: AM, 4.0k, 5 kHz steps
  if(bandPlanIdx == BANDPLAN_AUTO_SSB && left && currentCmd == CMD_NONE &&
     (currentMode == LSB || currentMode == USB || currentMode == CW) && inBroadcastBand(currentFrequency))
  {
    Band &band = bands[bandIdx];
    int bw = -1, st = -1;
    for(int i = 0 ; i <= getLastBandwidth(AM) ; i++) if(!strcmp(bandwidths[AM][i].desc, "4.0k")) bw = i;
    for(int i = 0 ; i <= getLastStep(AM) ; i++) if(steps[AM][i].step == 5000) st = i;
    band.bandMode = AM;
    band.currentFreq = currentFrequency;
    if(bw >= 0) band.bandwidthIdx = bw;
    if(st >= 0) band.currentStepIdx = st;
    selectBand(bandIdx, false);
    statusShow("Band plan", "Broadcast AM 4.0k");
    prefsRequestSave(SAVE_CUR_BAND);
    return(true);
  }
  if(bandPlanIdx != BANDPLAN_AUTO_SSB || !entered) return(false);
  if(seg->use == BP_BLOCKED)
  {
    statusShow("Band plan", "Not allowed here in this country");
    return(true);
  }
  // AM is switched only when tuning into a band from outside, so AM
  // chosen by hand inside the band stays until the band is left
  bool fromAM = currentMode == AM && fromOutside;
  if(currentMode != LSB && currentMode != USB && currentMode != CW && !fromAM) return(false);

  uint8_t mode;
  const char *bw;
  int stepHz;
  switch(seg->use)
  {
    case BP_CW:     mode = CW;  bw = "0.5k"; stepHz = 100;  break;
    case BP_BEACON: mode = CW;  bw = "0.5k"; stepHz = 100;  break;   // R6: 0.5k, as the beacon filter
    case BP_NARROW: mode = USB; bw = "3.0k"; stepHz = 1000; break;
    case BP_ALL:    mode = bandPlanPhoneIsLSB(currentFrequency) ? LSB : USB; bw = "2.2k"; stepHz = 1000; break;
    default:        return(false);
  }

  int bwIdx = bandwidthIndexOf(bw);
  int stepIdx = -1;
  for(int i = 0 ; i <= getLastStep(mode) ; i++) if(steps[mode][i].step == stepHz) stepIdx = i;
  Band &band = bands[bandIdx];
  if(mode == currentMode && (bwIdx < 0 || band.bandwidthIdx == bwIdx) && (stepIdx < 0 || band.currentStepIdx == stepIdx))
    return(false);

  band.bandMode = mode;
  band.currentFreq = currentFrequency;
  if(bwIdx >= 0) band.bandwidthIdx = bwIdx;
  if(stepIdx >= 0) band.currentStepIdx = stepIdx;
  selectBand(bandIdx, false);

  char line[32];
  snprintf(line, sizeof(line), "%s %s %s", bandPlanLabel(seg->use), bandModeDesc[mode], bw);
  statusShow("Band plan", line);
  prefsRequestSave(SAVE_CUR_BAND);
  return(true);
}

//
// FT8 page (RESONIK R3): the FT8 dial frequencies of the amateur bands in
// the band list (60 m is not in it), then the FT4 ones, always USB with the
// 3.0k filter. The
// page saves the whole band table on opening and puts it back on leaving, so
// the radio returns exactly to where it was.
//
static const struct { const char *band; uint32_t freq; uint8_t kind; } ft8Channels[] =
{
  { "160M", 1840000 }, { "80M", 3573000 }, { "40M", 7074000 }, { "30M", 10136000 },
  { "20M", 14074000 }, { "17M", 18100000 }, { "15M", 21074000 }, { "12M", 24915000 },
  { "10M", 28074000 },
  // FT4 (R3)
  { "80M", 3575000, true }, { "40M", 7047500, true }, { "30M", 10140000, true },
  { "20M", 14080000, true }, { "17M", 18104000, true }, { "15M", 21140000, true },
  { "12M", 24919000, true }, { "10M", 28180000, true },
  // FT2 (R6): FT4 at twice the speed, 3.75 s slots
  { "160M", 1846000, 2 }, { "80M", 3581000, 2 }, { "40M", 7052000, 2 }, { "30M", 10144000, 2 },
  { "20M", 14084000, 2 }, { "17M", 18108000, 2 }, { "15M", 21144000, 2 }, { "12M", 24923000, 2 },
  { "10M", 28184000, 2 },
  // WSPR (R11): the usual dial frequencies (USB), signals 1400..1600 Hz above them
  { "160M", 1836600, 3 }, { "80M", 3568600, 3 }, { "40M", 7038600, 3 }, { "30M", 10138700, 3 },
  { "20M", 14095600, 3 }, { "17M", 18104600, 3 }, { "15M", 21094600, 3 }, { "12M", 24924600, 3 },
  { "10M", 28124600, 3 },
};

int ft8ChannelCount() { return(ITEM_COUNT(ft8Channels)); }
const char *ft8ChannelName(int ch) { return(ft8Channels[ch].band); }
bool ft8ChannelIsFt4(int ch) { return(ft8Channels[ch].kind != 0); }
int ft8ChannelKind(int ch) { return(ft8Channels[ch].kind); }
uint32_t ft8ChannelFreq(int ch) { return(ft8Channels[ch].freq); }

static int bandIndexOf(const char *name)
{
  for(int i = 0 ; i < (int)ITEM_COUNT(bands) ; i++) if(!strcmp(bands[i].bandName, name)) return(i);
  return(-1);
}

int ft8ChannelOfCurrent()
{
  for(int i = 0 ; i < (int)ITEM_COUNT(ft8Channels) ; i++)
    if(!ft8Channels[i].kind && !strcmp(ft8Channels[i].band, bands[bandIdx].bandName)) return(i);
  return(-1);
}

// RESONIK R11: the WSPR channel for the band in use, else the one on 20M, else the first
int ft8WsprChannelOfCurrent()
{
  int fallback = -1, first = -1;
  for(int i = 0 ; i < (int)ITEM_COUNT(ft8Channels) ; i++)
  {
    if(ft8Channels[i].kind != 3) continue;
    if(first < 0) first = i;
    if(!strcmp(ft8Channels[i].band, bands[bandIdx].bandName)) return(i);
    if(!strcmp(ft8Channels[i].band, "20M")) fallback = i;
  }
  return(fallback >= 0 ? fallback : first);
}

void ft8SelectChannel(int ch)
{
  int idx = bandIndexOf(ft8Channels[ch].band);
  if(idx < 0) return;
  Band &band = bands[idx];
  band.bandMode = USB;
  band.currentFreq = ft8Channels[ch].freq;
  int bw = bandwidthIndexOf("3.0k");
  if(bw >= 0) band.bandwidthIdx = bw;
  for(int i = 0 ; i <= getLastStep(USB) ; i++) if(steps[USB][i].step == 1000) band.currentStepIdx = i;
  selectBand(idx, false);
}

static Band ft8SavedBands[ITEM_COUNT(bands)];
static int ft8SavedIdx = -1;

void ft8SaveRadio()
{
  memcpy(ft8SavedBands, bands, sizeof(bands));
  ft8SavedIdx = bandIdx;
  // The current frequency lives in the band only once it is saved there
  ft8SavedBands[bandIdx].currentFreq = currentFrequency;
  ft8SavedBands[bandIdx].bandMode = currentMode;
}

// RESONIK R5: the digital modes page listens in USB with the 3.0k filter
void digiSetUsb(uint32_t hz)
{
  uint32_t f = hz ? hz : currentFrequency;
  if(currentMode != USB || hz) tuneToFrequency(f, USB);
  int bw = bandwidthIndexOf("3.0k");
  if(bw >= 0 && bands[bandIdx].bandwidthIdx != bw)
  {
    bands[bandIdx].bandwidthIdx = bw;
    bands[bandIdx].currentFreq = currentFrequency;
    bands[bandIdx].bandMode = currentMode;
    selectBand(bandIdx, false);
  }
}

// R6: a decoder page closed because FM was chosen while it was open (a band
// button in Web Control): the other bands go back as they were, but the radio
// stays on the band and frequency just chosen (Mohammad, 2 Dec)
void ft8RestoreRadioKeepHere()
{
  if(ft8SavedIdx < 0) return;
  int b = bandIdx;
  uint32_t f = currentFrequency;
  uint8_t m = currentMode;
  memcpy(bands, ft8SavedBands, sizeof(bands));
  bands[b].currentFreq = f;
  bands[b].bandMode = m;
  ft8SavedIdx = -1;
  selectBand(b, false);
}

void ft8RestoreRadio()
{
  if(ft8SavedIdx < 0) return;
  memcpy(bands, ft8SavedBands, sizeof(bands));
  selectBand(ft8SavedIdx, false);
  ft8SavedIdx = -1;
}

//
// Tile menu (RESONIK): the main menu and Settings as full-screen pages of
// large coloured tiles with icons, three by two, in the style of the
// Signal Mini design. The encoder moves the highlight in reading order and a
// click selects, exactly as in the classic menu. Drawing is in TileDraw.h.
//
const lgfx::IFont *uiFont(bool small) { return(tileFont(small)); }
//
// Tile value screens (RESONIK): a setting opened from the tiles is shown
// full screen in the same style, as a list of values or as a number. Band,
// Memory, Seek, Scan, Date/Time and DSP Patches keep their classic panels.
//
typedef struct
{
  bool list;          // A list of values, else a number
  int count, idx;     // List: number of values and the one in use
  char value[16];     // Number: the value as shown
  const char *unit;   // Number: unit or a second line, may be nullptr
  int pct;            // Number: bar position 0..100, -1 for no bar
} TileValue;

static const uint8_t tileAmModes[] = { LSB, USB, AM, CW };

static const char *tileValueLabel(uint16_t cmd, int i)
{
  switch(cmd)
  {
    case CMD_MODE:      return(currentMode == FM ? bandModeDesc[FM] : bandModeDesc[tileAmModes[i]]);
    case CMD_STEP:      return(steps[currentMode][i].desc);
    case CMD_BANDWIDTH: return(bandwidths[currentMode][i].desc);
    case CMD_FM_REGION: return(fmRegions[i].desc);
    case CMD_RDS:       return(rdsMode[i].desc);
    case CMD_THEME:     return(theme[i].name);
    case CMD_UI:        return(uiLayoutDesc[i]);
    case CMD_FM_STEREO: return(fmStereoDesc[i]);
    case CMD_BANDPLAN:  return(bandPlanDesc[i]);
    case CMD_AUTOATT:   return(autoAttDesc[i]);
    case CMD_MENUSTYLE: return(menuStyleDesc[i]);
    case CMD_LOGGER:    return(loggerDesc[i]);
    case CMD_BEACON:    return(beaconMenuLabels[i]);
    case CMD_SLEEPMODE: return(sleepModeDesc[i]);
    case CMD_USBMODE:   return(usbModeDesc[i]);
    case CMD_TCPMODE:   return(tcpModeDesc[i]);
    case CMD_BLEMODE:   return(bleModeDesc[i]);
    case CMD_WIFIMODE:  return(wifiModeDesc[i]);
    case CMD_UPDATEFW:  return(updateFwActions[i]);
    case CMD_UTCOFFSET: return(timeZones[i].desc);
    case CMD_ZOOM:
    case CMD_ANTCAP:
    case CMD_ENC_ACCEL: return(i ? "On" : "Off");
    case CMD_SCROLL:    return(i ? "Reversed" : "Normal");
    case CMD_CWSTRIP:   return(cwStripDesc[i]);
    case CMD_UPDSET:    return(updNoticeDesc[i]);
    case CMD_BATTDISP:  return(battDispDesc[i]);
    case CMD_DECAUDIO:  return(decAudioDesc[i]);
    case CMD_AMP_CLASS: return(ampClassDesc[i]);
    case CMD_FT8HOP:    return(ft8HopDesc[i]);
    case CMD_PSKREP:    return(pskRepDesc[i]);
    case CMD_WSPRNET:   return(wsprNetDesc[i]);
    case CMD_KNOB:      return(knobDesc[i]);
    case CMD_FREQLOCK:  return(freqLockDesc[i]);
    case CMD_WIFIPOWER: return(wifiPowerDesc[i]);
    case CMD_BLEPOWER:  return(blePowerDesc[i]);
    case CMD_PERF:      return(perfDesc[i]);
    case CMD_BPAREA:    return(bandPlanAreaDesc[i]);
    default:            return("");
  }
}

static bool tileValueGet(uint16_t cmd, TileValue &v)
{
  v.list = true;
  v.unit = nullptr;
  v.pct = -1;
  v.value[0] = '\0';
  switch(cmd)
  {
    case CMD_MODE:
      v.count = currentMode == FM ? 1 : ITEM_COUNT(tileAmModes);
      v.idx = 0;
      for(int j = 0 ; currentMode != FM && j < v.count ; j++) if(tileAmModes[j] == currentMode) v.idx = j;
      return(true);
    case CMD_STEP:      v.count = getLastStep(currentMode) + 1; v.idx = bands[bandIdx].currentStepIdx; return(true);
    case CMD_BANDWIDTH: v.count = getLastBandwidth(currentMode) + 1; v.idx = bands[bandIdx].bandwidthIdx; return(true);
    case CMD_FM_REGION: v.count = ITEM_COUNT(fmRegions); v.idx = FmRegionIdx; return(true);
    case CMD_RDS:       v.count = ITEM_COUNT(rdsMode); v.idx = rdsModeIdx; return(true);
    case CMD_THEME:     v.count = getTotalThemes(); v.idx = themeIdx; return(true);
    case CMD_UI:        v.count = ITEM_COUNT(uiLayoutDesc); v.idx = uiLayoutIdx; return(true);
    case CMD_FM_STEREO: v.count = ITEM_COUNT(fmStereoDesc); v.idx = fmStereoIdx; return(true);
    case CMD_BANDPLAN:  v.count = ITEM_COUNT(bandPlanDesc); v.idx = bandPlanIdx; return(true);
    case CMD_AUTOATT:   v.count = ITEM_COUNT(autoAttDesc); v.idx = autoAttIdx; return(true);
    case CMD_MENUSTYLE: v.count = ITEM_COUNT(menuStyleDesc); v.idx = menuStyleIdx; return(true);
    case CMD_LOGGER:    v.count = 5; v.idx = loggerIdx; return(true);
    case CMD_BEACON:    v.count = BEACON_MENU_COUNT; v.idx = beaconMenuIdx(); return(true);
    case CMD_SLEEPMODE: v.count = ITEM_COUNT(sleepModeDesc); v.idx = sleepModeIdx; return(true);
    case CMD_USBMODE:   v.count = ITEM_COUNT(usbModeDesc); v.idx = usbModeIdx; return(true);
    case CMD_TCPMODE:   v.count = ITEM_COUNT(tcpModeDesc); v.idx = tcpModeIdx; return(true);
    case CMD_BLEMODE:   v.count = ITEM_COUNT(bleModeDesc); v.idx = bleModeMenuIdx; return(true);
    case CMD_WIFIMODE:  v.count = ITEM_COUNT(wifiModeDesc); v.idx = wifiModeIdx; return(true);
    case CMD_UPDATEFW:  v.count = ITEM_COUNT(updateFwActions); v.idx = updateFwIdx; return(true);
    case CMD_UTCOFFSET: v.count = ITEM_COUNT(timeZones); v.idx = utcOffsetIdx; return(true);
    case CMD_ZOOM:      v.count = 2; v.idx = zoomMenu ? 1 : 0; return(true);
    case CMD_ANTCAP:    v.count = 2; v.idx = autoAntennaCapacitor ? 1 : 0; return(true);
    case CMD_ENC_ACCEL: v.count = 2; v.idx = encoderAcceleration ? 1 : 0; return(true);
    case CMD_SCROLL:    v.count = 2; v.idx = scrollDirection > 0 ? 0 : 1; return(true);
    case CMD_CWSTRIP:   v.count = 2; v.idx = cwStripIdx; return(true);
    case CMD_UPDSET:    v.count = 2; v.idx = updNoticeIdx; return(true);
    case CMD_BATTDISP:  v.count = 4; v.idx = battDispIdx; return(true);
    case CMD_DECAUDIO:  v.count = 2; v.idx = decAudioIdx; return(true);
    case CMD_AMP_CLASS: v.count = 2; v.idx = ampClassD ? 1 : 0; return(true);
    case CMD_FT8HOP:    v.count = 2; v.idx = ft8HopIdx; return(true);
    case CMD_PSKREP:    v.count = 3; v.idx = pskRepIdx; return(true);
    case CMD_WSPRNET:   v.count = 3; v.idx = wsprNetIdx; return(true);
    case CMD_BPAREA:    v.count = BP_AREA_COUNT; v.idx = bandPlanArea; return(true);
    case CMD_KNOB:      v.count = 2; v.idx = encoderHalfStep ? 1 : 0; return(true);
    case CMD_FREQLOCK:  v.count = 2; v.idx = freqLock; return(true);
    case CMD_WIFIPOWER: v.count = wifiPowerCount; v.idx = wifiPowerIndex(); return(true);
    case CMD_BLEPOWER:  v.count = blePowerCount; v.idx = blePowerIndex(); return(true);
    case CMD_PERF:      v.count = 3; v.idx = perfIdx; return(true);
  }

  v.list = false;
  switch(cmd)
  {
    case CMD_VOLUME:
      snprintf(v.value, sizeof(v.value), "%d", volume);
      v.unit = muteOn(MUTE_MAIN) ? "Muted" : nullptr;
      v.pct = volume * 100 / 63;
      return(true);
    case CMD_BRT:
      snprintf(v.value, sizeof(v.value), "%d", currentBrt);
      v.pct = (currentBrt - 10) * 100 / 245;
      return(true);
    case CMD_SQUELCH:
    {
      uint8_t sq = currentSquelch[currentMode] & 0x7f;
      bool snrSq = currentSquelch[currentMode] & 0x80;
      if(sq) snprintf(v.value, sizeof(v.value), "%d", sq); else strcpy(v.value, "Off");
      v.unit = sq ? (snrSq ? "dB SNR" : "dBuV") : (snrSq ? "SNR" : "RSSI");
      return(true);
    }
    case CMD_SOFTMUTE:
      snprintf(v.value, sizeof(v.value), "%d", softMuteMaxAttIdx);
      v.unit = "dB max attenuation";
      v.pct = softMuteMaxAttIdx * 100 / 32;
      return(true);
    case CMD_AVC:
      if(isSSB() && ssbAvcHold) { strcpy(v.value, "Hold"); return(true); }
      snprintf(v.value, sizeof(v.value), "%d", isSSB() ? SsbAvcIdx : AmAvcIdx);
      v.unit = "dB max gain";
      return(true);
    case CMD_AGC:
      if(!agcNdx && !agcIdx) strcpy(v.value, "AGC On");
      else { snprintf(v.value, sizeof(v.value), "%d", agcNdx); v.unit = "Attenuation"; }
      return(true);
    case CMD_CAL:
      snprintf(v.value, sizeof(v.value), "%d", currentMode == LSB ? getCurrentBand()->lsbCal :
               (currentMode == USB || currentMode == CW) ? getCurrentBand()->usbCal : 0);
      v.unit = currentMode == LSB ? "Hz LSB" : "Hz USB";
      return(true);
    case CMD_OFFTIMER:
      if(offTimerMinutes) { snprintf(v.value, sizeof(v.value), "%u", offTimerMinutes); v.unit = "min"; }
      else strcpy(v.value, "Off");
      v.pct = offTimerMinutes * 100 / 240;
      return(true);
    case CMD_SLEEP:
      if(currentSleep) { snprintf(v.value, sizeof(v.value), "%u", currentSleep); v.unit = "s"; }
      else strcpy(v.value, "Off");
      v.pct = currentSleep * 100 / 255;
      return(true);
  }
  return(false);
}

static void tileDrawValue(uint16_t cmd, const TileValue &v)
{
  const TileCategory &c = tileCategories[tileCat];
  const TileEntry &e = c.items[tileValueItem];
  int ci = (tileValueItem + tileCat * 3 + 1) % 5;
  uint16_t col = tileColors[ci];
  bool light = ci >= 1 && ci <= 3;
  uint16_t ink = light ? TILE_NAVY : 0xFFFF;

  spr.fillSprite(0x0000);

  // Header in the tile's own colour, with its icon and the category
  spr.fillRoundRect(6, 6, 308, 40, 10, col);
  static const int8_t d[8][2] = {{-1,0},{1,0},{0,-1},{0,1},{-1,-1},{1,-1},{-1,1},{1,1}};
  for(int j = 0 ; j < 8 ; j++) tileDrawIcon(spr, e.icon, 30 + d[j][0], 26 + d[j][1], TILE_NAVY, col);
  tileDrawIconColor(spr, e.icon, 30, 26, col);
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(ink);
  spr.drawString(tileLabel(e.id), 58, 26, tileFont(false));
  spr.setTextDatum(MR_DATUM);
  spr.drawString(c.label, 304, 26, tileFont(true));

  const uint16_t muted = TILE_RGB(0x8F, 0xB3, 0xC0);
  if(v.list)
  {
    // Three rows; the highlighted one pops out in the tile's colour
    const int top = 56, rh = 24, vis = 3;
    int first = v.idx < 1 ? 0 : v.idx - 1;
    if(first > v.count - vis) first = v.count - vis;
    if(first < 0) first = 0;
    for(int k = 0 ; k < vis && first + k < v.count ; k++)
    {
      int i = first + k, y = top + k * (rh + 4);
      bool hl = i == v.idx;
      if(hl) spr.fillRoundRect(6, y - 2, 308, rh + 4, 8, col);
      else spr.fillRoundRect(10, y, 300, rh, 8, TILE_NAVY);
      spr.setTextDatum(ML_DATUM);
      spr.setTextColor(hl ? ink : 0xFFFF);
      spr.drawString(tileValueLabel(cmd, i), 24, y + rh / 2, tileFont(false));
    }
    if(v.count > vis)
    {
      int h = 3 * 28, bh = h * vis / v.count;
      int by = top + (h - bh) * first / (v.count - vis);
      spr.fillRoundRect(316, top, 3, h, 1, TILE_NAVY);
      spr.fillRoundRect(316, by, 3, bh, 1, 0xFFFF);
    }
  }
  else
  {
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(0xFFFF);
    spr.drawString(v.value, 160, v.pct >= 0 ? 84 : 92, &lgfx::fonts::FreeSansBold24pt7b);
    if(v.unit)
    {
      spr.setTextColor(muted);
      spr.drawString(v.unit, 160, v.pct >= 0 ? 112 : 130, tileFont(false));
    }
    if(v.pct >= 0)
    {
      int p = v.pct < 0 ? 0 : v.pct > 100 ? 100 : v.pct;
      spr.fillRoundRect(20, 128, 280, 12, 6, TILE_NAVY);
      if(p) spr.fillRoundRect(20, 128, 280 * p / 100 < 12 ? 12 : 280 * p / 100, 12, 6, tileColors[3]);
    }
  }

  spr.setTextDatum(BC_DATUM);
  spr.setTextColor(muted);
  // Wi-Fi: where to find the radio's web pages (R4)
  if(cmd == CMD_WIFIMODE) { spr.setTextColor(0xFFFF); spr.drawString(wifiInfoLine(), 160, 168, tileFont(true)); }
  else spr.drawString(v.list ? "Turn: choose   Click: done" : "Turn: adjust   Click: done", 160, 168, tileFont(true));
}

bool drawTileMenu()
{
  if(menuStyleIdx != MENU_STYLE_TILES) return(false);

  // A setting opened from the tiles: its value screen
  TileValue v;
  if(tileReturnCmd && currentCmd == tileReturnCmd && tileCat >= 0 && tileValueGet(currentCmd, v))
  {
    tileDrawValue(currentCmd, v);
    tileDrawStatus();
    return(true);
  }

  if(currentCmd != CMD_MENU) return(false);

  TileItem items[6];
  int count = 0, sel = 0, page = 0, pages = 1;

  if(tileCat < 0)
  {
    // Top level: one colour per category
    for(int k = 0 ; k < (int)ITEM_COUNT(tileCategories) ; k++)
      items[count++] = tileMake(tileCategories[k].label, tileCategories[k].icon, k);
    sel = tileSlot;
  }
  else
  {
    // A category page: Back, then up to five items in the five bright colours
    const TileCategory &c = tileCategories[tileCat];
    page = tileSlot / 6;
    pages = (c.count + 4) / 5;
    sel = tileSlot % 6;
    items[count++] = tileMake("Back", TI_BACK, 5);
    for(int i = page * 5 ; i < c.count && count < 6 ; i++)
      items[count++] = tileMake(tileLabel(c.items[i].id), c.items[i].icon, (i + tileCat * 3 + 1) % 5);
  }

  // Always on black, whatever the colour theme, so the tile colours read the same
  tileDrawPage(spr, items, count, sel, 0x0000, 0x7BEF, tileFont(false), false,
               &tileStyle, page, pages, tileFont(true));
  tileDrawStatus();
  return(true);
}

//
// RESONIK R4: every setting for the Web Control page. The page gets the
// list once (webMenuDef: names, groups, option lists), then the current
// values whenever they change (webMenuVals), and sets a value with
// webMenuSet(), which goes through the same functions as the knob, so the
// radio applies and saves it exactly as from its own menu.
// Not offered on the web: USB, TCP, Bluetooth and Wi-Fi modes and the
// firmware update (they could cut the connection), date and time (set
// from the internet), DSP patches and EiBi loading.
//
static void wjText(String &j, const char *v)
{
  j += '"';
  for(; v && *v; v++)
  {
    uint8_t c = *v;
    if(c == '"' || c == '\\') { j += '\\'; j += (char)c; }
    else if(c >= 0x20 && c < 0x7F) j += (char)c;
  }
  j += '"';
}

static void wjList(String &j, const char *const *labels, int count)
{
  j += '[';
  for(int i = 0; i < count; i++) { if(i) j += ','; wjText(j, labels[i]); }
  j += ']';
}

// One item: {"c":cmd,"g":group,"n":name,"t":type,...}
//   t "l" list (o = options), "n" number (min, max, step, unit), "b" on/off
static void wjItem(String &j, uint16_t cmd, const char *group, const char *name, const char *type)
{
  if(j.length() > 1) j += ',';
  j += "{\"c\":"; j += cmd;
  j += ",\"g\":"; wjText(j, group);
  j += ",\"n\":"; wjText(j, name);
  j += ",\"t\":\""; j += type; j += '"';
}

static void wjNum(String &j, int lo, int hi, int step, const char *unit)
{
  j += ",\"min\":"; j += lo; j += ",\"max\":"; j += hi; j += ",\"s\":"; j += step;
  if(unit) { j += ",\"u\":"; wjText(j, unit); }
  j += '}';
}

void webMenuDef(String &j)
{
  const char *labels[128];
  int n;
  j = "[";
  // Tuning
  wjItem(j, CMD_BAND, "Tuning", "Band", "l");
  n = 0; for(int i = 0; i < getTotalBands() && n < 128; i++) labels[n++] = bands[i].bandName;
  j += ",\"o\":"; wjList(j, labels, n); j += '}';
  wjItem(j, CMD_MODE, "Tuning", "Mode", "d"); j += '}';         // Options change with the band
  wjItem(j, CMD_STEP, "Tuning", "Step", "d"); j += '}';
  wjItem(j, CMD_BANDWIDTH, "Tuning", "Filter", "d"); j += '}';
  wjItem(j, CMD_FREQLOCK, "Tuning", "Frequency lock", "b"); j += '}';
  wjItem(j, CMD_CAL, "Tuning", "SSB calibration", "n"); wjNum(j, -MAX_CAL, MAX_CAL, 10, "Hz");
  // Audio
  wjItem(j, CMD_VOLUME, "Audio", "Volume", "n"); wjNum(j, 0, 63, 1, nullptr);
  wjItem(j, CMD_SQUELCH, "Audio", "Squelch", "n"); wjNum(j, 0, 127, 1, nullptr);
  wjItem(j, CMD_SOFTMUTE, "Audio", "Soft mute", "n"); wjNum(j, 0, 32, 1, "dB");
  wjItem(j, CMD_AVC, "Audio", "AVC max gain", "n"); wjNum(j, 12, 90, 2, "dB");
  wjItem(j, CMD_FM_STEREO, "Audio", "FM stereo", "l"); j += ",\"o\":"; wjList(j, fmStereoDesc, ITEM_COUNT(fmStereoDesc)); j += '}';
  wjItem(j, CMD_FM_REGION, "Audio", "FM de-emphasis", "l");
  n = 0; for(int i = 0; i < (int)ITEM_COUNT(fmRegions); i++) labels[n++] = fmRegions[i].desc;
  j += ",\"o\":"; wjList(j, labels, n); j += '}';
  // Receiver
  wjItem(j, CMD_AGC, "Receiver", "AGC / attenuator", "a"); j += '}';   // Range changes with the mode
  wjItem(j, CMD_AUTOATT, "Receiver", "Auto attenuation", "l"); j += ",\"o\":"; wjList(j, autoAttDesc, ITEM_COUNT(autoAttDesc)); j += '}';
  {
    // RESONIK R7: the active patch set, by the names given on the Patches page
    static char patchLabels[PATCH_SET_COUNT + 1][24];
    const char *pl[PATCH_SET_COUNT + 1];
    for(uint8_t slot = 0; slot <= PATCH_SET_COUNT; slot++)
    {
      snprintf(patchLabels[slot], sizeof(patchLabels[slot]), slot && !patchesModes(slot)? "%s (empty)" : "%s", patchSetName(slot));
      pl[slot] = patchLabels[slot];
    }
    wjItem(j, CMD_DSP_PATCHES, "Receiver", "DSP patches (upload and name them on the Patches page)", "l"); j += ",\"o\":"; wjList(j, pl, PATCH_SET_COUNT + 1); j += '}';
  }
  wjItem(j, CMD_RDS, "Receiver", "RDS", "l");
  n = 0; for(int i = 0; i < (int)ITEM_COUNT(rdsMode); i++) labels[n++] = rdsMode[i].desc;
  j += ",\"o\":"; wjList(j, labels, n); j += '}';
  wjItem(j, CMD_ANTCAP, "Receiver", "Automatic antenna capacitor", "b");
  j += ",\"h\":"; wjText(j, "For the MW1, MW2, MW3 and 160 m bands. Only works on a radio without a Hi-Z input circuit; leave it off if unsure."); j += '}';
  wjItem(j, CMD_BEACON, "Receiver", "Beacons", "l"); j += ",\"o\":"; wjList(j, beaconMenuLabels, BEACON_MENU_COUNT); j += '}';
  wjItem(j, CMD_BANDPLAN, "Receiver", "Band plan", "l"); j += ",\"o\":"; wjList(j, bandPlanDesc, ITEM_COUNT(bandPlanDesc)); j += '}';
  wjItem(j, CMD_BPAREA, "Receiver", "Plan area", "l"); j += ",\"o\":"; wjList(j, bandPlanAreaDesc, BP_AREA_COUNT); j += '}';
  wjItem(j, CMD_CWSTRIP, "Receiver", "CW decoder strip", "b"); j += '}';
  wjItem(j, CMD_AMP_CLASS, "Receiver", "Speaker amplifier. AB: cleanest sound. D: uses less current, may add noise on weak stations", "l"); j += ",\"o\":"; wjList(j, ampClassDesc, 2); j += '}';
  wjItem(j, CMD_FT8HOP, "Receiver", "FT8/FT4 page: after two quiet minutes, go to the next band that is open now", "l"); j += ",\"o\":"; wjList(j, ft8HopDesc, 2); j += '}';
  wjItem(j, CMD_PSKREP, "Receiver", "FT8/FT4 page: send the stations heard to PSK Reporter. Needs your callsign and locator on the radio, a clock, and Wi-Fi in a mode that connects. At exit: sent when the page is closed. Live: decoding pauses for a few slots about every ten minutes while the spots are sent", "l"); j += ",\"o\":"; wjList(j, pskRepDesc, 3); j += '}';
  wjItem(j, CMD_WSPRNET, "Receiver", "WSPR channels of the FT8 page: send the stations heard to wsprnet.org. Needs your callsign and locator on the radio, a clock, and Wi-Fi in a mode that connects. At exit: sent when the page is closed. Live: one window in five is given up to Wi-Fi when spots are waiting", "l"); j += ",\"o\":"; wjList(j, wsprNetDesc, 3); j += '}';
  wjItem(j, CMD_DECAUDIO, "Receiver", "Decoder audio for FT8, FT4 and Digital. 3 kHz: fast, leave it there. 6 kHz: twice the input and the work, slower page; only if decoding seems weak", "l"); j += ",\"o\":"; wjList(j, decAudioDesc, 2); j += '}';
  wjItem(j, CMD_LOGGER, "Receiver", "Signal logger", "l"); j += ",\"o\":"; wjList(j, loggerDesc, LOG_CLEAR); j += '}';
  // Display
  wjItem(j, CMD_BRT, "Display", "Brightness", "n"); wjNum(j, 10, 255, 5, nullptr);
  wjItem(j, CMD_THEME, "Display", "Theme", "l");
  n = 0; for(int i = 0; i < getTotalThemes() && n < 128; i++) labels[n++] = theme[i].name;
  j += ",\"o\":"; wjList(j, labels, n); j += '}';
  wjItem(j, CMD_UI, "Display", "Layout", "l"); j += ",\"o\":"; wjList(j, uiLayoutDesc, ITEM_COUNT(uiLayoutDesc)); j += '}';
  wjItem(j, CMD_MENUSTYLE, "Display", "Menu style", "l"); j += ",\"o\":"; wjList(j, menuStyleDesc, ITEM_COUNT(menuStyleDesc)); j += '}';
  wjItem(j, CMD_ZOOM, "Display", "Zoom menu", "b"); j += '}';
  wjItem(j, CMD_SCROLL, "Display", "Reverse scrolling", "b"); j += '}';
  wjItem(j, CMD_BATTDISP, "Display", "Battery shows", "l"); j += ",\"o\":"; wjList(j, battDispDesc, 4); j += '}';
  // Power and time
  wjItem(j, CMD_SLEEP, "Power and time", "Screen sleep", "n"); wjNum(j, 0, 255, 5, "s");
  wjItem(j, CMD_SLEEPMODE, "Power and time", "Sleep mode", "l"); j += ",\"o\":"; wjList(j, sleepModeDesc, ITEM_COUNT(sleepModeDesc)); j += '}';
  wjItem(j, CMD_OFFTIMER, "Power and time", "Off timer", "n"); wjNum(j, 0, 240, 5, "min");
  wjItem(j, CMD_PERF, "Power and time", "CPU speed (80 saves battery)", "l"); j += ",\"o\":"; wjList(j, perfDesc, ITEM_COUNT(perfDesc));
  j += ",\"h\":"; wjText(j, "Always 240 MHz while this page is open, so it answers quickly; your choice applies when you close it."); j += '}';
  wjItem(j, CMD_WIFIPOWER, "Power and time", "Wi-Fi power", "l"); j += ",\"o\":"; wjList(j, wifiPowerDesc, wifiPowerCount); j += '}';
  wjItem(j, CMD_BLEPOWER, "Power and time", "Bluetooth power", "l"); j += ",\"o\":"; wjList(j, blePowerDesc, blePowerCount); j += '}';
  wjItem(j, CMD_UTCOFFSET, "Power and time", "Time zone", "l");
  n = 0; for(int i = 0; i < (int)ITEM_COUNT(timeZones) && n < 128; i++) labels[n++] = timeZones[i].desc;
  j += ",\"o\":"; wjList(j, labels, n); j += '}';
  wjItem(j, CMD_KNOB, "Power and time", "Knob", "l"); j += ",\"o\":"; wjList(j, knobDesc, ITEM_COUNT(knobDesc)); j += '}';
  wjItem(j, CMD_ENC_ACCEL, "Power and time", "Knob speeds up when turned quickly", "b"); j += '}';
  wjItem(j, CMD_UPDSET, "Power and time", "New version notice", "b"); j += '}';
  j += ']';
}

static int webAgcMax() { return(currentMode == FM ? 27 : isSSB() ? 1 : 37); }

void webMenuVals(String &j)
{
  static const uint8_t amModes[] = { LSB, USB, AM, CW };
  j = "{\"v\":{";
  auto kv = [&j](uint16_t cmd, int v) { if(j[j.length() - 1] != '{') j += ','; j += '"'; j += cmd; j += "\":"; j += v; };
  kv(CMD_BAND, bandIdx);
  int pos = 0;
  if(currentMode != FM) for(int i = 0; i < (int)ITEM_COUNT(amModes); i++) if(amModes[i] == currentMode) pos = i;
  kv(CMD_MODE, pos);
  kv(CMD_STEP, bands[bandIdx].currentStepIdx > getLastStep(currentMode) ? defaultStepIdx[currentMode] : bands[bandIdx].currentStepIdx);
  kv(CMD_BANDWIDTH, getCurrentBandwidthIdx());
  kv(CMD_FREQLOCK, freqLock);
  kv(CMD_CAL, currentMode == LSB ? bands[bandIdx].lsbCal : bands[bandIdx].usbCal);
  kv(CMD_VOLUME, volume);
  kv(CMD_SQUELCH, currentSquelch[currentMode] & 0x7f);
  kv(CMD_SOFTMUTE, isSSB() ? SsbSoftMuteIdx : AmSoftMuteIdx);
  kv(CMD_AVC, isSSB() ? SsbAvcIdx : AmAvcIdx);
  kv(CMD_FM_STEREO, fmStereoIdx);
  kv(CMD_FM_REGION, FmRegionIdx);
  kv(CMD_AGC, agcIdx);
  kv(CMD_AUTOATT, autoAttIdx);
  kv(CMD_RDS, rdsModeIdx);
  kv(CMD_BEACON, beaconMenuIdx());
  kv(CMD_BANDPLAN, bandPlanIdx);
  kv(CMD_BPAREA, bandPlanArea);
  kv(CMD_CWSTRIP, cwStripIdx);
  kv(CMD_UPDSET, updNoticeIdx);
  kv(CMD_BATTDISP, battDispIdx);
  kv(CMD_DECAUDIO, decAudioIdx);
  kv(CMD_AMP_CLASS, ampClassD ? 1 : 0);
  kv(CMD_DSP_PATCHES, dspPatchesIdx);
  kv(CMD_FT8HOP, ft8HopIdx);
  kv(CMD_PSKREP, pskRepIdx);
  kv(CMD_WSPRNET, wsprNetIdx);
  kv(CMD_EIBI_REFRESH, eibiRefreshIdx);   // R8: EiBi page settings
  kv(CMD_EIBI_TIMES, eibiTimesIdx);
  kv(CMD_EIBI_RANGE, eibiRangeIdx);
  kv(CMD_LOGGER, loggerIdx < LOG_CLEAR ? loggerIdx : 0);
  kv(CMD_BRT, currentBrt);
  kv(CMD_THEME, themeIdx);
  kv(CMD_UI, uiLayoutIdx);
  kv(CMD_MENUSTYLE, menuStyleIdx);
  kv(CMD_ZOOM, zoomMenu ? 1 : 0);
  kv(CMD_SCROLL, scrollDirection < 0 ? 1 : 0);
  kv(CMD_SLEEP, currentSleep);
  kv(CMD_SLEEPMODE, sleepModeIdx);
  kv(CMD_OFFTIMER, offTimerMinutes);
  kv(CMD_PERF, perfIdx);
  kv(CMD_WIFIPOWER, wifiPowerIndex());
  kv(CMD_BLEPOWER, blePowerIndex());
  kv(CMD_UTCOFFSET, utcOffsetIdx);
  kv(CMD_KNOB, encoderHalfStep ? 1 : 0);
  kv(CMD_ENC_ACCEL, encoderAcceleration ? 1 : 0);
  kv(CMD_ANTCAP, autoAntennaCapacitor ? 1 : 0);
  // Options and limits that depend on the band and mode; "x" lists the
  // items that do nothing in this mode (the page greys them out)
  j += "},\"d\":{\""; j += CMD_MODE; j += "\":";
  if(currentMode == FM) { const char *fm[] = { bandModeDesc[FM] }; wjList(j, fm, 1); }
  else { const char *m[4]; for(int i = 0; i < 4; i++) m[i] = bandModeDesc[amModes[i]]; wjList(j, m, 4); }
  const char *labels[24];
  int n = getLastStep(currentMode) + 1;
  for(int i = 0; i < n && i < 24; i++) labels[i] = steps[currentMode][i].desc;
  j += ",\""; j += CMD_STEP; j += "\":"; wjList(j, labels, n < 24 ? n : 24);
  n = getLastBandwidth(currentMode) + 1;
  for(int i = 0; i < n && i < 24; i++) labels[i] = bandwidths[currentMode][i].desc;
  j += ",\""; j += CMD_BANDWIDTH; j += "\":"; wjList(j, labels, n < 24 ? n : 24);
  j += "},\"amax\":"; j += webAgcMax();
  j += ",\"x\":[";
  bool first = true;
  auto x = [&j, &first](uint16_t cmd) { if(!first) j += ','; first = false; j += cmd; };
  if(!isSSB()) x(CMD_CAL);
  if(currentMode == FM) { x(CMD_SOFTMUTE); x(CMD_AVC); }
  else { x(CMD_FM_STEREO); x(CMD_FM_REGION); x(CMD_RDS); }
  if(currentMode != CW) x(CMD_CWSTRIP);
  j += "]}";
}

// Set an item to a value; true when the radio needs a redraw
bool webMenuSet(uint16_t cmd, int32_t v)
{
  static const uint8_t amModes[] = { LSB, USB, AM, CW };
  switch(cmd)
  {
    case CMD_BAND:
      if(v < 0 || v >= getTotalBands() || v == bandIdx) return(false);
      doBand(v - bandIdx);
      break;
    case CMD_MODE:
      // From LSB, USB, AM or CW straight to another (never through FM)
      if(currentMode == FM || v < 0 || v >= (int)ITEM_COUNT(amModes) || amModes[v] == currentMode) return(false);
      doMode((int)amModes[v] - (int)currentMode);
      break;
    case CMD_STEP:
    {
      int cur = bands[bandIdx].currentStepIdx > getLastStep(currentMode) ? defaultStepIdx[currentMode] : bands[bandIdx].currentStepIdx;
      if(v < 0 || v > getLastStep(currentMode)) return(false);
      bands[bandIdx].currentStepIdx = cur;
      doStep(v - cur);
      break;
    }
    case CMD_BANDWIDTH:
    {
      int cur = getCurrentBandwidthIdx();
      if(v < 0 || v > getLastBandwidth(currentMode)) return(false);
      bands[bandIdx].bandwidthIdx = cur;
      doBandwidth(v - cur);
      break;
    }
    case CMD_FREQLOCK:   freqLock = v ? 1 : 0; prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_CAL:
      if(!isSSB()) return(false);
      doCal((v - (currentMode == LSB ? bands[bandIdx].lsbCal : bands[bandIdx].usbCal)) / 10);
      break;
    case CMD_VOLUME:     doVolume(v - volume); break;
    case CMD_SQUELCH:    doSquelch(v - (currentSquelch[currentMode] & 0x7f)); break;
    case CMD_SOFTMUTE:   if(currentMode == FM) return(false); doSoftMute(constrain(v, 0, 32) - (isSSB() ? SsbSoftMuteIdx : AmSoftMuteIdx)); break;
    case CMD_AVC:        if(currentMode == FM) return(false); doAvc((constrain(v, 12, 90) - (isSSB() ? SsbAvcIdx : AmAvcIdx)) / 2); break;
    case CMD_FM_STEREO:  if(v < 0 || v >= (int)ITEM_COUNT(fmStereoDesc)) return(false); doFmStereo(v - fmStereoIdx); break;
    case CMD_FM_REGION:  if(v < 0 || v >= (int)ITEM_COUNT(fmRegions)) return(false); doFmRegion(v - FmRegionIdx); break;
    case CMD_AGC:        doAgc(constrain(v, 0, webAgcMax()) - agcIdx); break;
    case CMD_AUTOATT:    if(v < 0 || v >= (int)ITEM_COUNT(autoAttDesc)) return(false); doAutoAtt(v - autoAttIdx); break;
    case CMD_RDS:        if(v < 0 || v >= (int)ITEM_COUNT(rdsMode)) return(false); doRDSMode(v - rdsModeIdx); break;
    case CMD_BANDPLAN:   if(v < 0 || v >= (int)ITEM_COUNT(bandPlanDesc)) return(false); doBandPlan(v - bandPlanIdx); break;
    case CMD_BEACON:
      // R5: -1 from the page's "Stop following": the Names setting is kept
      if(v == -1) { beaconFollow(-1); clearStationInfo(); identifyFrequency(currentFrequency); break; }
      if(v < 0 || v >= BEACON_MENU_COUNT) return(false);
      beaconMenuSet(v, true);
      break;
    case CMD_BPAREA:     if(v < 0 || v >= BP_AREA_COUNT) return(false); bandPlanArea = v; prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_CWSTRIP:    cwStripIdx = v ? 1 : 0; prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_UPDSET:     updNoticeIdx = v ? 1 : 0; prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_BATTDISP:   if(v < 0 || v > 3) return(false); battDispIdx = v; prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_DECAUDIO:   if(v < 0 || v > 1) return(false); decAudioIdx = v; prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_AMP_CLASS:  if(v < 0 || v > 1) return(false); if(setAmpClassD(v == 1)) prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_DSP_PATCHES:
      if(v < 0 || v > PATCH_SET_COUNT || (v && !patchesModes(v))) return(false);
      if(!patchesSelect(v)) { statusShow("Patch request busy", "Try again when finished"); return(false); }
      break;
    case CMD_FT8HOP:     if(v < 0 || v > 1) return(false); ft8HopIdx = v; prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_PSKREP:     if(v < 0 || v > 2) return(false); pskRepIdx = v; prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_WSPRNET:    if(v < 0 || v > 2) return(false); wsprNetIdx = v; prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_EIBI_REFRESH: if(v < 0 || v >= EIBI_REFRESH_COUNT) return(false); eibiRefreshIdx = v; prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_EIBI_TIMES:   if(v < 0 || v > 1) return(false); eibiTimesIdx = v; prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_EIBI_RANGE:   if(v < 0 || v > 1) return(false); eibiRangeIdx = v; prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_LOGGER:     if(v < 0 || v >= LOG_CLEAR) return(false); loggerIdx = v; prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_BRT:        doBrt((constrain(v, 10, 255) - (int)currentBrt) / 5); break;
    case CMD_THEME:      if(v < 0 || v >= getTotalThemes()) return(false); doTheme(v - themeIdx); break;
    case CMD_UI:         if(v < 0 || v >= (int)ITEM_COUNT(uiLayoutDesc)) return(false); doUILayout(v - uiLayoutIdx); break;
    case CMD_MENUSTYLE:  if(v < 0 || v >= (int)ITEM_COUNT(menuStyleDesc)) return(false); doMenuStyle(v - menuStyleIdx); break;
    case CMD_ZOOM:       if((v != 0) != zoomMenu) doZoom(1); break;
    case CMD_SCROLL:     if((v != 0) != (scrollDirection < 0)) doScrollDir(1); break;
    case CMD_SLEEP:      doSleep((constrain(v, 0, 255) - (int)currentSleep) / 5); break;
    case CMD_SLEEPMODE:  if(v < 0 || v >= (int)ITEM_COUNT(sleepModeDesc)) return(false); doSleepMode(v - sleepModeIdx); break;
    case CMD_OFFTIMER:   if((constrain(v, 0, 240) - (int)offTimerMinutes) / 5) doOffTimer((constrain(v, 0, 240) - (int)offTimerMinutes) / 5); break;
    case CMD_PERF:       if(v < 0 || v > 2) return(false); perfIdx = v; perfApply(); prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_WIFIPOWER:  if(v < 0 || v >= (int)wifiPowerCount) return(false); wifiSetPowerIndex(v); prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_BLEPOWER:   if(v < 0 || v >= (int)blePowerCount) return(false); bleSetPowerIndex(v); prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_UTCOFFSET:  if(v < 0 || v >= (int)ITEM_COUNT(timeZones)) return(false); doUTCOffset(v - utcOffsetIdx); break;
    case CMD_KNOB:       setEncoderHalfStep(v != 0); prefsRequestSave(SAVE_SETTINGS); break;
    case CMD_ENC_ACCEL:  if((v != 0) != encoderAcceleration) doEncoderAcceleration(); break;
    case CMD_ANTCAP:     if((v != 0) != autoAntennaCapacitor) doAntennaCapacitor(); break;
    default:             return(false);
  }
  return(true);
}

// Memories: the slots in use, for the page's list
void webMemoriesJson(String &j)
{
  j = "{\"mem\":[";
  bool first = true;
  for(int i = 0; i < getTotalMemories(); i++)
  {
    Memory m = getMemory(i);
    if(!m.freq) continue;
    if(!first) j += ',';
    first = false;
    j += "{\"i\":"; j += i; j += ",\"f\":"; j += (unsigned long)m.freq;
    j += ",\"m\":"; wjText(j, m.mode < ITEM_COUNT(bandModeDesc) ? bandModeDesc[m.mode] : "?");
    j += ",\"b\":"; wjText(j, m.band < getTotalBands() ? bands[m.band].bandName : "?");
    char name[11]; memcpy(name, m.name, 10); name[10] = 0;
    j += ",\"n\":"; wjText(j, name);
    j += '}';
  }
  j += "]}";
}

// 't' tune to a slot, 'd' clear it, 's' store the current station in the
// first free slot. True when the radio needs a redraw.
bool webMemoryAction(char action, int slot)
{
  if(action == 's')
  {
    for(int i = 0; i < getTotalMemories(); i++)
    {
      Memory m = getMemory(i);
      if(m.freq) continue;
      m.freq = currentFrequency;
      m.band = bandIdx;
      m.mode = currentMode;
      memset(m.name, 0, sizeof(m.name));
      setMemory(i, m);
      prefsRequestSave(SAVE_MEMORIES);
      return(false);
    }
    return(false);
  }
  if(slot < 0 || slot >= getTotalMemories()) return(false);
  Memory m = getMemory(slot);
  if(!m.freq) return(false);
  if(action == 'd')
  {
    m.freq = 0;
    setMemory(slot, m);
    prefsRequestSave(SAVE_MEMORIES);
    return(false);
  }
  memoryIdx = slot;
  return(tuneToMemory(&m));
}

//
// RESONIK R5: setup wizard at first start (or after a factory reset): time
// zone, knob type, band plan area, then Wi-Fi. Each choice is applied as it
// is turned; a click goes on, a short press skips the rest.
//
uint8_t wizardDone = 0;
static int wizStep = 0;
static int wizWifi = 0;
static int wizLoc = 0;
static const char *const wizWifiDesc[] = { "Set up Wi-Fi now", "Later" };
static const char *const wizLocDesc[] = { "Set my locator now", "Later" };
#define WIZ_STEPS 5

static void wizFinish()
{
  wizardDone = 1;
  prefsRequestSave(SAVE_SETTINGS);
  currentCmd = CMD_NONE;
}

bool wizardTick()
{
  static bool offered = false;
  if(wizardDone || offered || millis() < 2500 || currentCmd != CMD_NONE || sleepOn()) return(false);
  offered = true;
  wizStep = 0;
  currentCmd = CMD_WIZARD;
  return(true);
}

void wizardTurn(int enc)
{
  switch(wizStep)
  {
    case 0: doUTCOffset(enc); break;
    case 1: if(enc) { setEncoderHalfStep(!encoderHalfStep); prefsRequestSave(SAVE_SETTINGS); } break;
    case 2: bandPlanArea = wrap_range(bandPlanArea, enc, 0, BP_AREA_COUNT - 1); prefsRequestSave(SAVE_SETTINGS); break;
    case 3: wizLoc = wrap_range(wizLoc, enc, 0, 1); break;
    case 4: wizWifi = wrap_range(wizWifi, enc, 0, 1); break;
  }
}

void wizardClick(bool shortPress)
{
  if(shortPress) { wizFinish(); return; }
  if(++wizStep < WIZ_STEPS) return;
  wizFinish();
  // R6: the locator page first, then Wi-Fi if both were asked for
  if(wizLoc == 0) locatorOpen(wizWifi == 0);
  else if(wizWifi == 0) wifiSetupOpen();
}

void drawWizard()
{
  static const char *const question[WIZ_STEPS] =
    { "Your time zone", "Knob: clicks per turn", "Band plan for your licence", "Your locator (for maps)", "Wi-Fi" };
  const char *const *labels;
  int count, idx;
  switch(wizStep)
  {
    case 0:
    {
      static const char *tz[ITEM_COUNT(timeZones)];
      for(int i = 0; i < (int)ITEM_COUNT(timeZones); i++) tz[i] = timeZones[i].desc;
      labels = tz; count = ITEM_COUNT(timeZones); idx = utcOffsetIdx; break;
    }
    case 1:  labels = knobDesc; count = 2; idx = encoderHalfStep ? 1 : 0; break;
    case 2:  labels = bandPlanAreaDesc; count = BP_AREA_COUNT; idx = bandPlanArea; break;
    case 3:  labels = wizLocDesc; count = 2; idx = wizLoc; break;
    default: labels = wizWifiDesc; count = 2; idx = wizWifi; break;
  }
  char line[40];
  spr.fillSprite(TH.bg);
  spr.fillRoundRect(4, 3, 312, 24, 6, TH.menu_bg);
  spr.setTextDatum(ML_DATUM);
  spr.setTextColor(TH.menu_hdr);
  spr.drawString("Welcome to RESONIK", 12, 15, uiFont(false));
  spr.setTextDatum(MR_DATUM);
  snprintf(line, sizeof(line), "%d of %d", wizStep + 1, WIZ_STEPS);
  spr.drawString(line, 308, 15, uiFont(true));
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.text);
  spr.drawString(question[wizStep], 160, 44, uiFont(false));
  // The choice with its neighbours above and below
  for(int d = -1; d <= 1; d++)
  {
    int i = idx + d;
    if(i < 0 || i >= count) continue;
    int y = 92 + d * 28;
    if(!d) spr.fillRoundRect(40, y - 12, 240, 24, 6, TH.menu_hl_bg);
    spr.setTextColor(d ? TH.text_muted : TH.menu_hl_text);
    spr.drawString(labels[i], 160, y, uiFont(d != 0));
  }
  spr.setTextDatum(BC_DATUM);
  spr.setTextColor(TH.text_muted);
  spr.drawString(wizStep < WIZ_STEPS - 1 ? "Turn: choose  Click: next  Press: skip" : "Turn: choose  Click: done", 160, 169, uiFont(true));
}
