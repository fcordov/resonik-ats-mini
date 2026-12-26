Host tests (a computer, not the radio). Not part of the firmware.

* `wtest.cpp`  WSPR decoder: `g++ -std=c++17 -O2 -I../ats-mini wtest.cpp` (edit the include path at the top). Modes: `synth N`, `multi`, `noise N`, `wav file.wav`, `bbfile file.bb`.
* `proto.py`   Python prototype of the WSPR encoder; checks against the symbols `wsprsim` (WSJT-X) prints for "K1ABC FN42 33" and "EP2MHB LL58 23".
* `t_net.cpp`  the wsprnet.org request text.
* `t_psk_parse.cpp`, `psk_ipfix_parse.py`  the PSK Reporter message parsing and an independent IPFIX decoder.
