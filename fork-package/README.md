# RESONIK ATS Mini firmware, fork with PSK Reporter and WSPR

> **Unofficial fork** of [ep3mhb/resonik-ats-mini](https://github.com/ep3mhb/resonik-ats-mini) (RESONIK edition of the ATS Mini firmware by Mohammad Bahrololoum, EP2MHB), which is itself built on [esp32-si4732/ats-mini](https://github.com/esp32-si4732/ats-mini). It is not made or endorsed by the RESONIK author. The RESONIK name and symbol are the original project's; the licence covers the code only.

As should be clear from the file structure, this is a fork of the original work of EP2MHB (GitHub: ep3mhb), the RESONIK firmware. As a ham radio operator I wanted my FT8 decodes uploaded to PSK Reporter, and later my WSPR decodes to WSPRnet, so with the help of an AI assistant I added those features. Everything else is the original RESONIK firmware (r9, based on ats-mini 2.48) and is unchanged. The original README follows after this section.

## What this fork adds

| Feature | Where |
|---|---|
| **PSK Reporter upload** of the stations decoded on the FT8/FT4 page | Menu → Ham & SWL → **PSK Report** (Off / At exit / Live) |
| **Callsign** setting (used by both uploads) | Menu → Ham & SWL → **Callsign** |
| **WSPR page**: decodes two-minute WSPR windows on nine HF channels | Menu → Ham & SWL → **WSPR** |
| **WSPRnet upload** of the stations decoded on the WSPR page | Menu → Ham & SWL → **WSPRnet** (Off / At exit / Live) |

In the Ham & SWL menu these come first, in the order they are set up: **Callsign, Locator, FT8/FT4, WSPR, PSK Report, WSPRnet**, then the older items.

Both uploads need your **Callsign** and **Locator** (Menu → Ham & SWL → Locator) to be set, the **clock** to be set before the page is opened, and the **Wi-Fi mode** to be one that connects to a network: **Connect**, **AP+Connect** or **Sync Only**.

A longer guide is in [docs/PSK_REPORTER_AND_WSPR.md](docs/PSK_REPORTER_AND_WSPR.md).

### PSK Reporter upload for the FT8/FT4 page

Sends the stations decoded on the FT8/FT4 page to pskreporter.info, the way WSJT-X does (IPFIX over UDP to `report.pskreporter.info:4739`, format from <https://pskreporter.info/pskdev.html>).

**Use**

1. Menu → Ham & SWL → **Locator**, and the new **Callsign** page: set both.
2. Menu → Ham & SWL → **PSK Report**: **At exit** or **Live**.
3. Wi-Fi mode must connect to a network (Connect, AP+Connect or Sync Only), and the clock must be set before the FT8 page is opened.

* **At exit:** spots queue while the page is open (the decoder and Wi-Fi share ADC2, so Wi-Fi is off) and are sent when Wi-Fi is back.
* **Live:** about every ten minutes the page pauses decoding for a few slots, brings Wi-Fi up, sends, and goes back to decoding.

The bottom left of the FT8 and WSPR pages shows a **down arrow** with the number of messages decoded and an **up arrow** with the number of spots uploaded (to PSK Reporter on the FT8 page, to WSPRnet on the WSPR page), both counted since the radio was switched on; the up arrow shows `-` when no upload is set. The bottom right shows your **callsign and locator** as they are sent to the services (in yellow, as `no call` or `no locator`, when not set yet). This replaces the old "Turn: band  Press: exit" hint. Your reports appear on pskreporter.info under your callsign as the receiver.

**Behaviour**

* The sender of each message is worked out as WSJT-X does (CQ, directed CQ, replies). Hashed callsigns, free text and FT2 are not reported.
* Each station is reported once an hour per band and mode; datagrams go out at most every five minutes plus a random delay; the spot time is the slot start, not the decode time.
* Queue in PSRAM (300 spots), oldest dropped; spots older than two hours are not sent.
* New settings are stored as `PskRep` and `PskCall`; no settings version bump is needed.

### WSPR page and WSPRnet upload

A new page (Menu → Ham & SWL → **WSPR**) decodes WSPR-2 on nine channels, USB dial frequencies 1.8366, 3.5686, 7.0386, 10.1387, 14.0956, 18.1046, 21.0946, 24.9246 and 28.1246 MHz. It opens on the channel of the band in use (20 m if that band has none) and the knob steps through the WSPR channels only; the FT8 entry keeps to FT8, FT4 and FT2. Decoded stations are listed with SNR, audio frequency, callsign, locator and power, over a 1400–1600 Hz waterfall. The clock must be set, because WSPR windows start at the even minute.

**WSPRnet** sends each spot to wsprnet.org the way WSJT-X does (one HTTP POST of the web form to `http://wsprnet.org/post/`).

* **At exit:** sent when the page is closed and Wi-Fi is back.
* **Live:** after four collected windows, with spots waiting, the fifth window is given to Wi-Fi: decoding pauses, Wi-Fi comes up, the spots (including those of the window just decoded) are sent, Wi-Fi goes off and decoding resumes at the next window. With no spots waiting, no window is given up.

**The decoder** is new (`WsprRx.h`), written from the published protocol description; no code from other WSPR decoders is used. It does a sync search over time, frequency and drift, fine tuning per candidate, soft symbols and a Fano sequential decoder, and subtracts the signals it has decoded before searching again. Compound and hashed callsigns (WSPR message types 2 and 3) are not decoded. It runs in its own task while the next window is collected.

### Not done / known limits

* Persian and Arabic manuals and the website pages are not updated. The Callsign cannot yet be typed from Web Control (the Off / At exit / Live settings are there).
* The FT8 page and the WSPR page cannot upload while they are decoding and Wi-Fi is off (the ADC2 limit above); that is why there are "At exit" and "Live" modes.
* WSPR: on a deliberately hard recording the decoder found 6 of the 8 stations the reference decoder finds (see Testing). The WSPR timing relies on the radio's audio sample clock being accurate over two minutes; this is not yet verified on many radios.
* The firmware still identifies itself as `v2.48-r9` (the PSK Reporter "decoding software" and the WSPRnet "version" fields read `RESONIK ats-mini v2.48-r9`). The radio's update check looks at the original project's releases, so a later original release would replace this fork's features.

### Files

New: `PskReporter.h` (pure helpers: parsing, de-duplication, IPFIX builder), `PskReporter.cpp` (queue, sender job, Callsign page), `WsprRx.h` (WSPR receiver core, pure C++), `Wspr.h` / `Wspr.cpp` (window buffers and decode task), `WsprNet.h` / `WsprNet.cpp` (WSPRnet queue and uploader).
Touched: `Ft8.cpp/.h`, `Network.cpp`, `CwAudio.cpp`, `Menu.cpp/.h`, `Storage.cpp`, `Draw.cpp`, `PageControl.h`, `ats-mini.ino`, `Makefile`, and two files in `changelog/`.
Settings stored as `PskRep`, `PskCall` and `WsprNet`. Host test programs are in [host-tests/](host-tests/).

### Testing

* **PSK Reporter:** message parsing (29 cases) and de-duplication tested on a computer; datagrams decoded with an independent IPFIX parser (the receiver record is identical to the example in the PSK Reporter specification). Run on a real ATS Mini: spots appear on pskreporter.info in both At exit and Live modes.
* **WSPR decoder:** the encoder tables (message packing, code polynomials, interleaver, sync vector) reproduce the symbols of WSJT-X's `wsprsim` exactly. Simulated signals decode reliably down to about −27 dB (half of them at −28 dB) with the SNR estimate within 0.3 dB; five stations of different strength, drift and timing decode together; 60 windows of pure noise gave no false decodes. On WSJT-X's sample recording `150426_0918.wav` it decodes 6 of the 8 stations that `wsprd` finds, with the same frequency and DT and SNR within about 1 dB. The WSJT-X tools were used only as references on a computer; nothing of them is in this repository.
* **WSPRnet:** the request text is tested on a computer against the fields WSJT-X sends. Run on a real ATS Mini: the WSPR page decodes. *(Add here your result for the upload to wsprnet.org: which mode, and whether your spots appeared on the site.)*
* Built with arduino-cli for esp32s3 (OPI and QSPI PSRAM profiles).

### Which file do I need?

Check **Settings → About** on your radio: PSRAM 8192K is `ospi`, 2048K is `qspi` (see "Which file do I need?" in the original README below). Each release of this fork has four files:

| File | Use |
|---|---|
| `resonik-wspr4-ospi-app-OTA.bin` / `…-qspi-app-OTA.bin` | The app only, to update a radio that already runs RESONIK: write it with esptool at **0x10000**. Your settings are kept. |
| `resonik-wspr4-ospi-8mb-FULL-FLASH.bin` / `…-qspi-8mb-FULL-FLASH.bin` | A complete 8 MB image (bootloader, partitions and app): write it at **0x0**. It **erases all settings**; use it from the official ats-mini firmware or when in doubt. |

Make a backup first (see the upstream [backup guide](https://esp32-si4732.github.io/ats-mini/recovery.html)); you can always go back by USB. Checksums are in `SHA256SUMS.txt`. Example: `esptool --chip esp32s3 --port COM5 write_flash 0x10000 resonik-wspr4-ospi-app-OTA.bin`.

### Disclaimer

This fork was written with the help of an AI assistant and has been tested on one radio by one person. It is provided as is, under the MIT licence of the original project. Use it at your own risk, and please report problems here, not to the original author. Be a good citizen of the reporting networks: the PSK Reporter and WSPRnet uploads follow the rate and de-duplication rules of those services, so do not change them to send more often.

---

# Original README (RESONIK edition, r9)

<img src="docs/resonik-symbol.svg" width="56" alt="RESONIK symbol">

# RESONIK edition of the ATS Mini firmware

[![GitHub downloads](https://img.shields.io/github/downloads/ep3mhb/resonik-ats-mini/total?label=GitHub%20downloads&color=108AB1)](https://github.com/ep3mhb/resonik-ats-mini/releases)
[![Web installs](https://img.shields.io/endpoint?url=https%3A%2F%2Fresonik.mikroutik.com%2Fapi%2Fbadge%3Ftype%3Dweb)](https://resonik.mikroutik.com)
[![Total downloads](https://img.shields.io/endpoint?url=https%3A%2F%2Fresonik.mikroutik.com%2Fapi%2Fbadge%3Ftype%3Dtotal)](https://resonik.mikroutik.com)

![ATS Mini V4 with the RESONIK start screen](docs/radio-resonik.png)

An improved firmware for the **ATS Mini** pocket receiver (ESP32-S3 + SI4732): LW, MW, SW and FM, with AM, LSB, USB and CW.
It is built on the open-source [ats-mini](https://github.com/esp32-si4732/ats-mini) firmware and keeps everything it does,
adding features for shortwave listeners and radio amateurs.

> **Based on ats-mini 2.48.** The "commits behind" count that GitHub shows above comes from upstream's history rewrite,
> not from missing changes: the ats-mini 2.47 and 2.48 changes are in RESONIK.

> **Latest release: [v2.48-r9](https://github.com/ep3mhb/resonik-ats-mini/releases/latest)** (R9, 5 December 2026).

Website, browser installer and manual: **<https://resonik.mikroutik.com>** · [فارسی](https://resonik.mikroutik.com/fa/) · [العربية](https://resonik.mikroutik.com/ar/) · [Hardware](https://resonik.mikroutik.com/hardware/)

What has been released and what comes next: [roadmap (PDF)](https://resonik.mikroutik.com/resonik-roadmap.pdf) · [نقشه‌ی راه فارسی (PDF)](https://resonik.mikroutik.com/resonik-roadmap-fa.pdf) · [خارطة الطريق بالعربية (PDF)](https://resonik.mikroutik.com/resonik-roadmap-ar.pdf), source in `docs/roadmap/`. Ideas for the roadmap are welcome in [Discussions](https://github.com/ep3mhb/resonik-ats-mini/discussions).

## What v2.48-r9 adds

- **Wi-Fi QR box follows the mode:** never in Sync Only or Off, stays until you turn or click, shows again each time you
  choose a mode
- **AP Only QR codes:** one to join the radio's own network, then one that opens Web Control
- **Join a network keeps Sync Only** (sets the clock, then Wi-Fi goes off)
- **Fixed:** the Wi-Fi mode is saved at once (Off no longer comes back as Connect after a quick restart); changing the
  mode no longer needs a restart; "No WiFi connection" says why; "Time sync failed" on a second sync
  ([#9](https://github.com/ep3mhb/resonik-ats-mini/issues/9))
- Manuals (English, Persian, Arabic): the Wi-Fi chapter updated

## Also included (from v2.48-r8)

- **EiBi page on the radio** (Menu → Ham & SWL → EiBi): **On Air** now, the **Full schedule** of the season, and
  **Search** by station, language, country, frequency, target area and hour
- **EiBi settings** on the radio and in Web Control: Refresh (when opened, quarter hour, at changes, every minute),
  Times (local or UTC) and Range (all LW-SW or the current band)
- **Web Control → EiBi**: On air now, and the full schedule with a summary, filters and search, no row limit
- Full language and country names, each once, and more flags
- **Fixed:** On Air lists the whole schedule ([#8](https://github.com/ep3mhb/resonik-ats-mini/issues/8)) and starts
  at 150 kHz ([#7](https://github.com/ep3mhb/resonik-ats-mini/issues/7))
- Manuals (English, Persian, Arabic): an EiBi section

## Also included (from v2.48-r7)

- **DSP patch sets with names**, chosen on the radio or in Web Control; decoders always run on the Default patch
- **Quieter SSB tuning with uploaded patches** ([#6](https://github.com/ep3mhb/resonik-ats-mini/issues/6));
  uploaded patches are experimental, made by others and **not supported**

## And from v2.48-r6

- **On Air** (now part of the EiBi page): the broadcasters on the air now, click to tune; in Web Control flags,
  filters, distance and direction from your locator
- **Locator** on the radio (and in the setup wizard), shared with Web Control
- **Propagation** that keeps its data and says why an update failed, with a three-day **Kp forecast**; in Web Control
  night shading, sunrise and sunset and the best bands now from your locator
- **SSTV** pictures (Martin, Scottie, Robot 36), **FT2**, **FT8 Hop** to the open bands, and an FT8 clock that corrects itself
- **CW decoder** finds the note by itself; click changes the filter, push and turn fine-tunes; frequency marks in the text
- **Web Control:** place the tone on the waterfall, a signal graph, pop-out windows
- **Wi-Fi:** a QR code that opens Web Control; saved networks connect without the password ([#5](https://github.com/ep3mhb/resonik-ats-mini/issues/5))
- From ats-mini 2.47/2.48: **FM-DX**, **Amp Class**, battery calibration, the receiver's name, **CAT TS-2000**
- Manuals (English, Persian, Arabic): the R6 chapters

## Also included (from v2.46-r5)

- **Digital page** (Menu → Ham & SWL → Digital): RTTY (amateur and DWD weather), NAVTEX on eleven channels, PSK31 and
  WEFAX weather charts, decoded on the radio; the whole text is kept, to read back on the radio or save (needs the V4B board)
- **Decodes tab in Web Control:** live waterfall, FT8/FT4 decodes with country and flag, a map of the stations heard,
  DX alarm, Save log, the decoded text and weather charts, a NAVTEX timetable; start and tune the decoders from the browser
- **Band View** (also in the browser) and **Auto-Store**; **Freq Entry**, a number pad for the frequency
- **Setup wizard** at first start, **backup and restore** of all settings, a **Status page** that grades the radio's health,
  a **new version notice**, and the battery as icon, volts or percent
- **Decoder Audio:** 3 kHz fast or 6 kHz full
- From ats-mini: **CAT TS-480 over USB, Wi-Fi and Bluetooth**, the antenna **Capacitor**, **Enc. Accel.** (knob speed-up),
  Wi-Fi and Bluetooth power in dBm
- The Scanner tile is now **Auto Scan**; every page of the radio's web portal has the same frame, with links to the site,
  the manual and GitHub
- Manuals: the R5 chapters and an appendix, **Learning the digital modes** (English, Persian and Arabic PDF, web manual)

## Also included (from v2.46-r4, R4.1)

- Brought up to upstream ats-mini **v2.46**: mute and squelch now stay as they were across band and mode changes
- **CW decoder page:** the sound no longer drops when the page opens; it plays at least at the FT8 page's level

## And from v2.45-r4

- **Web Control:** the whole radio in a browser on your phone or computer: frequency, S-meter, RDS, every setting,
  memories, bands and modes, a band scope (click a signal to tune), a live world map of the NCDXF/IARU beacons,
  and Listen (experimental, V4B)
- **Wi-Fi on the radio:** one Wi-Fi page with the IP address, Mode, Power, and Join a network with an on-screen keyboard
- **Seek in SSB and CW**, on the radio and in the browser
- The classic menu has the same six groups as the tile menu; faster band and mode changes; dark radio web pages
- Beacons: Off or Names only; betas update to the release over Wi-Fi

## And from v2.45-r3

- FT8 and FT4 decoder on a full-screen page with waterfall; it decodes even without a clock, finding the slot timing from the stations heard (needs the V4B board, speaker line on GPIO11)
- CW (Morse) decoder page, and a CW strip on the normal screen
- Band scanner (the Auto Scan tile): the knob sets the direction; holds on signals, 5 s per station on AM and FM broadcasts
- Automatic band plan: mode, filter and step follow the segment you tune into; Plan Area All regions, Region 1, 2, 3, Iran or UAE
- Frequency lock, Wi-Fi power (in dBm from v2.46-r5) and processor speed (Battery, Balanced, Fast)
- Fixes: no freezes on slow networks after Wi-Fi connects, seek stays inside the band, smoother SSB tuning

## And from v2.45-r2

- A new default menu: six categories of large coloured tiles (Tuning, Audio, Memory, Ham & SWL, Display, System),
  settings shown full screen; the classic menu stays available
- NCDXF/IARU beacon tracker: names the beacon on the air, or follows one beacon across the five bands
- Memory scan, stopping on signals
- Signal logger to a CSV file, downloadable from the radio's web page
- Propagation data (solar flux, A and K index, band conditions) from hamqsl.com
- Kenwood TS-480 CAT control over USB, and from v2.46-r5 over Wi-Fi (TCP) and Bluetooth (flrig, Hamlib, WSJT-X receive, logging programs)
- EiBi schedules with days of the week, language and target area
- System → Knob: 20 or 30 clicks per turn, for the two kinds of encoder

## And from v2.45-r1

- CW mode: true CW frequency shown, narrow filter, 10 Hz steps
- IARU Region 1 band plan on the tuning scale, with automatic LSB/USB
- Dual clock (UTC and local time) with named time zones and automatic daylight saving
- Battery time remaining
- Automatic attenuation when strong stations overload the receiver
- The clock survives switching off: automatic time sync at power-on, with a web-time fallback for networks that block NTP

Coming next: decoding in the browser from the phone's or computer's audio, a full-screen FT8 map on the radio, WSPR and more (see the [roadmap](https://resonik.mikroutik.com/resonik-roadmap.pdf)).

## Which file do I need?

Each release has two variants. Check **Settings → About** on your radio (on RESONIK r2: **Menu → System → About**):

| PSRAM shown | Variant |
|---|---|
| 8192K (8 MB, octal) | `ospi` |
| 2048K (2 MB, quad) | `qspi` |

The `lilygo-t-embed` variant is only for the LILYGO T-Embed SI4732.

## Installing

- **In the browser:** <https://resonik.mikroutik.com>, Install button (Chrome or Edge on a computer).
- **From a RESONIK version:** Menu → System → Update FW (on r1: Settings → Update FW).
- **From the official ats-mini firmware:** by USB, once; after that, Settings → Update FW works.
- **By USB:** download `resonik-ats-mini-v2.48-r9-ospi.zip` (or `-qspi`) from the release, unzip, and flash with
  esptool-js / esptool as described in the upstream [flashing guide](https://esp32-si4732.github.io/ats-mini/flash.html):
  `ats-mini.ino.bootloader.bin` at 0x0, `ats-mini.ino.partitions.bin` at 0x8000, `boot_app0.bin` at 0xe000 and
  `ats-mini.ino.bin` at 0x10000. Your settings are kept.

Make a backup first (see the upstream [backup guide](https://esp32-si4732.github.io/ats-mini/recovery.html)).
You can always go back to the official firmware by USB.

## Versions

Release tags look like `v2.45-r1`: the ats-mini version the edition is based on, then the RESONIK release number.
A new upstream release (for example 2.46) is merged in and released as `v2.46-r1`.

## Building

Same as upstream: `make -C ats-mini` with arduino-cli, profile `esp32s3-ospi` or `esp32s3-qspi`
(see [development](https://esp32-si4732.github.io/ats-mini/development.html)). Unit tests: `make -C ats-mini test`.
GitHub Actions builds every push; running Build Firmware with a version such as `v2.45-r2` tags the branch and publishes the release.

## Credits and licence

This is a fork of [esp32-si4732/ats-mini](https://github.com/esp32-si4732/ats-mini) (MIT licence). The original
authors: PU2CLR (Ricardo Caratti), Volos Projects, Ralph Xavier, Sunnygold, Goshante, G8PTN (Dave), R9UCL (Max Arnold),
Marat Fayzullin, and all ats-mini contributors. The original README is in [README-upstream.md](README-upstream.md).

RESONIK edition by Mohammad Bahrololoum (EP2MHB). Released under the same MIT licence — see [LICENSE](LICENSE).

RESONIK and the RESONIK symbol are the project's name and mark; the licence covers the code, not the name or mark.
