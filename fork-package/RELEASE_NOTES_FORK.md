# PSK Reporter and WSPR for the RESONIK ATS Mini firmware (unofficial fork)

Based on RESONIK v2.48-r9 (ats-mini 2.48). Everything else is unchanged.

## New
* **PSK Reporter upload** for the FT8/FT4 page: Menu → Ham & SWL → PSK Report (Off / At exit / Live), with a new Callsign page.
* **WSPR page**: Menu → Ham & SWL → WSPR, nine HF channels, a new WSPR decoder.
* **WSPRnet upload** for the WSPR page: Menu → Ham & SWL → WSPRnet (Off / At exit / Live: one window in five goes to Wi-Fi when spots are waiting).

In the Ham & SWL menu: Callsign, Locator, FT8/FT4, WSPR, PSK Report, WSPRnet come first. The FT8 and WSPR pages show messages decoded (down arrow) and spots uploaded (up arrow) at the bottom left, and your callsign and locator at the bottom right.

Needs your Callsign and Locator, the clock set before opening the page, and a Wi-Fi mode that connects to a network (Connect, AP+Connect or Sync Only). See `docs/PSK_REPORTER_AND_WSPR.md`.

## Files
| File | Use |
|---|---|
| `resonik-wspr4-ospi-app-OTA.bin`, `resonik-wspr4-qspi-app-OTA.bin` | App only, esptool at 0x10000. Keeps settings. For a radio that already runs RESONIK. |
| `resonik-wspr4-ospi-8mb-FULL-FLASH.bin`, `resonik-wspr4-qspi-8mb-FULL-FLASH.bin` | Complete image at 0x0. Erases settings. |

`ospi` is for radios with 8 MB (octal) PSRAM, `qspi` for 2 MB (quad); see Settings → About. Back up your radio first. SHA-256 sums in `SHA256SUMS.txt`.

## Known limits
Types 2/3 WSPR messages (compound, hashed callsigns) are not decoded; the WSPR decoder found 6 of the 8 stations of a hard reference recording; WSPR timing depends on the radio's audio sample clock; the Callsign cannot be typed from Web Control; Persian/Arabic manuals not updated. Tested on one radio.

Unofficial fork, made with the help of an AI assistant, provided as is under the MIT licence of the original project.
