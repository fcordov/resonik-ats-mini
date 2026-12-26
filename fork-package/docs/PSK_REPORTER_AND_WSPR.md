# PSK Reporter and WSPR on the ATS Mini (RESONIK fork)

A short guide to the features this fork adds. The code is in `PskReporter.*`, `WsprRx.h`, `Wspr.*` and `WsprNet.*` in `ats-mini/`.

## 1. Set up once

1. **Wi-Fi.** Menu → System → Wi-Fi: use **Connect**, **AP+Connect** or **Sync Only** and join your network. *Off* and *AP Only* cannot reach the internet.
2. **Locator.** Menu → Ham & SWL → Locator (4 or 6 characters, for example `LL58qd`).
3. **Callsign.** Menu → Ham & SWL → Callsign (the first item of that menu). Turn to change the character in the box, click for the next box, a blank box saves, a short press leaves without saving. Letters, digits and `/`, up to 12 characters.
4. **The clock.** Both services need the time to be right. It is set when the radio joins Wi-Fi and syncs. Do this *before* opening the FT8 or WSPR page: the page checks at opening, and says "No clock: not reporting" (FT8) or "WSPR needs the clock" if it is missing.

## 2. FT8 / FT4 to PSK Reporter

Menu → Ham & SWL → **PSK Report**:

| Setting | What happens |
|---|---|
| Off | Nothing is sent. |
| At exit | Spots wait in a queue while the FT8 page is open. When you close the page, Wi-Fi comes back and they are sent. |
| Live | About every ten minutes, if spots are waiting, the page stops decoding for a few slots ("PSK Reporter: sending..." in the footer), Wi-Fi comes up, the spots are sent, Wi-Fi goes off and decoding resumes. |

Why the pauses? The decoder reads the audio through a pin (ADC2) that the Wi-Fi radio also uses, so the two cannot run together.

* The bottom left of the page shows a down arrow with the number of messages decoded and an up arrow with the number of spots uploaded, both since the radio was switched on. The up arrow shows `-` when PSK Report is Off. The bottom right shows the callsign and locator that will be sent (yellow `no call` / `no locator` when missing). A short press (half a second to two seconds) still leaves the page and turning still changes band; the on-screen hint for that was removed to make room.
* Find your reports on pskreporter.info by searching your callsign (as the monitor / receiver).
* Each station is reported once an hour per band and mode; FT2, free text and hashed callsigns are not reported; datagrams are at most five minutes apart plus a random delay.

## 3. WSPR

Menu → Ham & SWL → **WSPR** opens the page on the WSPR channel of the band in use (20 m if the band has none). Turn the knob to change band: 160, 80, 40, 30, 20, 17, 15, 12 and 10 m, USB dial frequencies 1.8366, 3.5686, 7.0386, 10.1387, 14.0956, 18.1046, 21.0946, 24.9246 and 28.1246 MHz. Click clears the list, a short press leaves.

* WSPR windows are two minutes long, from the even minute. A window is decoded after it has been collected whole, and the window in progress when the page opens is incomplete and skipped, so the first decodes appear after the next full window plus the decoding time: usually within two to five minutes of opening the page.
* The list shows SNR, audio frequency (1400–1600 Hz) and `CALL GRID dBm`. The waterfall covers 1400–1600 Hz.
* Only standard messages (type 1) are decoded; compound and hashed callsigns are not.

Menu → Ham & SWL → **WSPRnet**:

| Setting | What happens |
|---|---|
| Off | Nothing is sent. |
| At exit | Spots wait in a queue (300 spots, 3 hours); when you close the page and Wi-Fi comes back they are posted to wsprnet.org one by one. |
| Live | After four collected windows, with spots waiting, the fifth window is given to Wi-Fi: decoding pauses, Wi-Fi comes up, the spots are sent, Wi-Fi goes off and decoding resumes. With nothing waiting no window is given up. |

## 4. Troubleshooting

| What you see | Likely reason |
|---|---|
| The up arrow shows `-` | PSK Report (or WSPRnet) is Off. |
| The up arrow stays at 0 while the down arrow rises | Nothing has been sent yet. In *At exit* mode the page has to be closed first; in *Live* wait up to ten minutes. If it never sends: the Callsign or Locator is missing or invalid, the clock was not set when the page opened (the page says so), or the Wi-Fi mode / network is not joined. |
| The down arrow stays at 0 | Nothing is being decoded: check the band, the audio level and (for WSPR) that the first window has finished. |
| "Send failed, will retry" | No internet, or the service did not answer. The spots stay queued and it tries again later (PSK Reporter after two minutes, WSPRnet after two minutes; a failed Live pause waits ten to twenty minutes). |
| The screen went black and does not wake | You held the knob for more than two seconds, which is the radio's sleep mode. Hold it again for two seconds. A short press (half a second to two seconds) leaves a page. |
| WSPR shows nothing for several minutes | Normal for the first window. Also check the band is open and the audio level is not zero (the page says "No audio on the decoder input"). |
| Web Control is open in the browser | It keeps Wi-Fi on, and uploads then wait until the page is closed. |

## 5. Details for the curious

* **PSK Reporter** uses IPFIX over UDP to `report.pskreporter.info:4739`, as described at <https://pskreporter.info/pskdev.html>. Each datagram carries the receiver record (callsign, locator, software) and the spots (callsign, frequency = dial + audio offset, SNR, mode, locator if the message had one, slot start time). Descriptors are sent in the first three datagrams and then hourly.
* **WSPRnet** receives, for each spot, the same form fields WSJT-X posts: date and time of the window, SNR, DT, drift, frequency, call, locator and power of the sender, and your callsign, locator and dial frequency.
* **The WSPR decoder** works at 375 Hz baseband and needs about 0.6 MB of PSRAM, allocated the first time the WSPR page is opened. A window takes roughly half a minute to decode; it runs in a separate task, so the next window is collected meanwhile.
