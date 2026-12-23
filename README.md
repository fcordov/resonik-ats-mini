# RESONIK ATS Mini firmware, fork with FT8 and WSPR reported onto PSK reporter and WSPRnet

> **Unofficial fork** of [ep3mhb/resonik-ats-mini](https://github.com/ep3mhb/resonik-ats-mini) (RESONIK edition of the ATS Mini firmware by Mohammad Bahrololoum, EP2MHB), which is itself built on [esp32-si4732/ats-mini](https://github.com/esp32-si4732/ats-mini). It is not made or endorsed by the RESONIK author. The RESONIK name and symbol are the original project's; the licence covers the code only.

As should be clear from the file structure, this is a fork of the original work of EP2MHB (GitHub: ep3mhb), the RESONIK firmware. As a ham radio operator I wanted my FT8 decodes uploaded to PSK Reporter, and later my WSPR decodes to WSPRnet, so with the help of an AI assistant I added those features. Everything else is the original RESONIK firmware (r9, based on ats-mini 2.48) and is unchanged. The original README follows after this section.

## What this fork adds

| Feature | Where |
|---|---|
| **PSK Reporter upload** of the stations decoded on the FT8/FT4 page | Menu → Ham & SWL → **PSK Report** (Off / At exit / Live) |
| **Callsign** setting (used by both uploads) | Menu → Ham & SWL → **Callsign** |
| **WSPR page**: decodes two-minute WSPR windows on nine HF channels | Menu → Ham & SWL → **WSPR** |
| **WSPRnet upload** of the stations decoded on the WSPR page | Menu → Ham & SWL → **WSPRnet** (Off / At exit / Live) |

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

The FT8 footer shows `PSK n` (spots waiting) and `PSK sent N`. Your reports appear on pskreporter.info under your callsign as the receiver.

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

### Files

New: `PskReporter.h` (pure helpers: parsing, de-duplication, IPFIX builder), `PskReporter.cpp` (queue, sender job, Callsign page), `WsprRx.h` (WSPR receiver core, pure C++), `Wspr.h` / `Wspr.cpp` (window buffers and decode task), `WsprNet.h` / `WsprNet.cpp` (WSPRnet queue and uploader).
Touched: `Ft8.cpp/.h`, `Network.cpp`, `CwAudio.cpp`, `Menu.cpp/.h`, `Storage.cpp`, `Draw.cpp`, `PageControl.h`, `ats-mini.ino`, `Makefile`, and two files in `changelog/`.
Settings stored as `PskRep`, `PskCall` and `WsprNet`. Host test programs are in [host-tests/](host-tests/).

### Which file do I need?

Check **Settings → About** on your radio: PSRAM 8192K is `ospi`, 2048K is `qspi` (see "Which file do I need?" in the original README below). Each release of this fork has four files:

| File | Use |
|---|---|
| `resonik-wspr2-ospi-app-OTA.bin` / `…-qspi-app-OTA.bin` | The app only, to update a radio that already runs RESONIK: write it with esptool at **0x10000**. Your settings are kept. |
| `resonik-wspr2-ospi-8mb-FULL-FLASH.bin` / `…-qspi-8mb-FULL-FLASH.bin` | A complete 8 MB image (bootloader, partitions and app): write it at **0x0**. It **erases all settings**; use it from the official ats-mini firmware or when in doubt. |

Make a backup first (see the upstream [backup guide](https://esp32-si4732.github.io/ats-mini/recovery.html)); you can always go back by USB. Checksums are in `SHA256SUMS.txt`. Example: `esptool --chip esp32s3 --port COM5 write_flash 0x10000 resonik-wspr2-ospi-app-OTA.bin`.

### Disclaimer

This fork was written with the help of an AI assistant and has been tested on one radio by one person. It is provided as is, under the MIT licence of the original project. Use it at your own risk, and please report problems here, not to the original author. Be a good citizen of the reporting networks: the PSK Reporter and WSPRnet uploads follow the rate and de-duplication rules of those services, so do not change them to send more often.

## Credits and licence

This is a fork of [esp32-si4732/ats-mini](https://github.com/esp32-si4732/ats-mini) (MIT licence). The original
authors: PU2CLR (Ricardo Caratti), Volos Projects, Ralph Xavier, Sunnygold, Goshante, G8PTN (Dave), R9UCL (Max Arnold),
Marat Fayzullin, and all ats-mini contributors. The original README is in [README-upstream.md](README-upstream.md).

RESONIK edition by Mohammad Bahrololoum (EP2MHB). Released under the same MIT licence — see [LICENSE](LICENSE).

RESONIK and the RESONIK symbol are the project's name and mark; the licence covers the code, not the name or mark.
