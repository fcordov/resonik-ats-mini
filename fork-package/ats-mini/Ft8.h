#ifndef FT8_H
#define FT8_H

// RESONIK R3: FT8 page. Decodes FT8 and FT4 from the speaker line on GPIO11 (ADC2)
// with the CW decoder's sampler at 12 kHz. See Ft8.cpp.

#include <stdint.h>

bool ft8Tick();                 // From the main loop; true when the screen needs a redraw
void ft8PageOpen();
void wsprPageOpen();            // R11: the same page on the WSPR channels
void ft8Turn(int16_t enc);      // Knob: next or previous FT8 band
void ft8Clear();                // Click: clear the list
void drawFt8Page();

#include <Arduino.h>
bool ft8WebBatch(uint32_t *seen, String &j);   // R5: new decodes for the browser
bool ft8WebRow(uint32_t *seen, String &j);     // R5: newest waterfall row
int ft8SampleRate();                           // R5: 6000 or 12000 Hz
void ft8WebOpen(int ch);                       // R5: Web Control opens the page on a channel
int ft8WebChannel();                           // R5: channel being decoded, -1 = page closed

// In Menu.cpp: FT8 dial frequencies and the radio set-up around the page
int ft8ChannelCount();
int ft8ChannelOfCurrent();      // FT8 channel of the band in use, or -1
int ft8WsprChannelOfCurrent();  // R11: WSPR channel of the band in use (20M if the band has none), or -1
void ft8SelectChannel(int ch);  // Band, USB 3.0k on the FT8 dial frequency
const char *ft8ChannelName(int ch);
bool ft8ChannelIsFt4(int ch);    // FT4 or FT2 (four tones)
int ft8ChannelKind(int ch);      // R6: 0 FT8, 1 FT4, 2 FT2
uint32_t ft8ChannelFreq(int ch); // R6: dial frequency, Hz
extern uint8_t ft8HopIdx;         // R6: FT8 Hop setting, 0 Off, 1 On    // R3: FT4 channel (7.5 s slots)
void ft8SaveRadio();
void ft8RestoreRadio();
void ft8RestoreRadioKeepHere();

#endif // FT8_H
