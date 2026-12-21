# PSK Reporter upload for the FT8/FT4 page

Sends the stations decoded on the FT8/FT4 page to pskreporter.info, the way WSJT-X does (IPFIX over UDP to report.pskreporter.info:4739, format from https://pskreporter.info/pskdev.html).

## Use
1. Menu → Ham & SWL → **Locator**, and the new **Callsign** page: set both.
2. Menu → Ham & SWL → **PSK Report**: **At exit** or **Live**.
3. Wi-Fi mode must connect to a network (Connect, AP+Connect or Sync Only), and the clock must be set before the FT8 page is opened.

* **At exit**: spots queue while the page is open (the decoder and Wi-Fi share ADC2, so Wi-Fi is off) and are sent when Wi-Fi is back.
* **Live**: about every ten minutes the page pauses decoding for a few slots, brings Wi-Fi up, sends, goes back to decoding.

The FT8 footer shows `PSK n` (waiting) and `PSK sent N`.

## Behaviour
* Sender of each message worked out as WSJT-X does (CQ, directed CQ, replies); hashed callsigns, free text and FT2 are not reported.
* Each station once an hour per band and mode; datagrams at most every five minutes plus a random delay; spot time is the slot start, not the decode time.
* Queue in PSRAM (300 spots), oldest dropped; spots older than two hours are not sent.
* New settings stored as `PskRep` and `PskCall`; no settings version bump needed.

## Files
New: `PskReporter.h` (pure helpers: parsing, de-duplication, IPFIX builder), `PskReporter.cpp` (queue, sender job, Callsign page). Touched: `Ft8.cpp`, `Network.cpp`, `CwAudio.cpp`, `Menu.cpp/.h`, `Storage.cpp`, `Draw.cpp`, `ats-mini.ino`, `Makefile`.

## Testing
* Host-tested: message parsing (29 cases), de-duplication, and datagrams decoded with an independent IPFIX parser (receiver record identical to the example in the PSK Reporter spec).
* Built with arduino-cli for esp32s3 (OPI and QSPI PSRAM profiles).
* Run on a real ATS Mini: spots appear on pskreporter.info in both At exit and Live modes.

## Not done
Persian/Arabic manuals and website pages are not updated. Callsign cannot yet be typed from Web Control (the On/Off/Live setting is there).

## Disclaimer
As it should be clear from the file structure, this is a fork from the original work of EP3MHB with the Resonik firmware (https://github.com/ep3mhb/resonik-ats-mini). Since I am a HAM operator, for me it was relevant to have my FT8 decodes uploaded, that's why with the aid of AI I added that feature to the Resonik firmware.
