# PSK Reporter upload, WSPR page and WSPRnet upload

Offered to ep3mhb/resonik-ats-mini. Happy for it to be taken in part (the PSK Reporter part is independent of the WSPR part), changed, or left as a fork.

## 1. PSK Reporter upload for the FT8/FT4 page
Sends the decoded stations to pskreporter.info the way WSJT-X does (IPFIX over UDP to `report.pskreporter.info:4739`). Menu → Ham & SWL → PSK Report: **At exit** (queue while the page is open, send when Wi-Fi is back) or **Live** (about every ten minutes the page pauses a few slots for Wi-Fi). New **Callsign** page (the Locator page's way of typing). Sender of each message as WSJT-X; FT2, hashed calls and free text not reported; once an hour per station, band and mode; at most one datagram per five minutes plus a random delay; spot time is the slot start. Queue of 300 spots in PSRAM.

## 2. WSPR page
Menu → Ham & SWL → WSPR: nine HF channels, 2-minute windows. New decoder `WsprRx.h` (pure C++, written from the published protocol, no other decoder's code): front end to 375 Hz baseband, sync search with drift on whitened spectra, per-candidate fine tuning, Fano decoder, subtraction and a second pass. Type 1 messages only.
Checks on a computer against WSJT-X's `wsprd`/`wsprsim` as references (nothing copied): encoder tables identical to `wsprsim`; simulated signals decode to about -27 dB with SNR within 0.3 dB; 5 of 5 mixed stations; no false decodes in 60 noise windows; 6 of 8 on WSJT-X's sample recording, same frequency and DT, SNR within about 1 dB.

## 3. WSPRnet upload
One HTTP POST per spot to `http://wsprnet.org/post/` with WSJT-X's fields. **At exit**, or **Live** (after four windows with spots waiting, the fifth is given to Wi-Fi).

## Files
New: `PskReporter.h/.cpp`, `WsprRx.h`, `Wspr.h/.cpp`, `WsprNet.h/.cpp`. Touched: `Ft8.cpp/.h`, `Network.cpp`, `CwAudio.cpp`, `Menu.cpp/.h`, `Storage.cpp`, `Draw.cpp`, `PageControl.h`, `ats-mini.ino`, `Makefile`, `changelog/`.

## Not done / not tested
Manuals and website not updated; Callsign not editable in Web Control; no unit tests added to the repository (host test programs are in `host-tests/`, offered if wanted); WSPR timing over two minutes and decode time not yet measured on many radios.
