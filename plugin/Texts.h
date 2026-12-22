/* the tooltips and the short offline manual */
#pragma once
#include "SwtdHelp.h"
static const swtd::TipText kTips[] = {
    { "LOW", u8"How hard the bass (below 160 Hz) is worked on." },
    { "MID", u8"How hard the middle is worked on." },
    { "HIGH", u8"How hard the highs (above 2.8 kHz) are worked on." },
    { "DOWN", u8"Pushes loud parts down, in all three bands." },
    { "UP", u8"Lifts quiet parts up, in all three bands." },
    { "TIME", u8"All attack and release times. Low: fast and nervous. High: slow and smooth." },
    { "DEPTH", u8"How much of it altogether. 0 %: untouched." },
    { "OUTPUT", u8"The level at the end." },
    { "DISPLAY", u8"Each pillar is a band: the light is its level, the numbers what is done to it." },
    { "PRESET", u8"Click: the list, save and folder. The arrows: the one before, the next." },
    { "PRO", u8"Every control. The same sound, only more knobs." },
};
static const swtd::ManLine kManual[] = {
    { 'P', u8"A three-band compressor that works from both sides: loud parts down, quiet parts up.", u8"" },
    { 'H', u8"Order in 10 seconds", u8"" },
    { 'R', u8"STEP 1", u8"Load it on a synth, a bass or a bus (maker swtdr34mz)." },
    { 'R', u8"STEP 2", u8"Turn DEPTH up until it is too much, then back a little." },
    { 'R', u8"STEP 3", u8"Balance the bands with LOW, MID and HIGH." },
    { 'H', u8"Good to hear", u8"" },
    { 'P', u8"DEPTH scales the gain instead of mixing in the dry sound, so nothing is ever cancelled between the bands. Silence stays silence: UP never lifts the noise floor.", u8"" },
    { 'H', u8"Good to know", u8"" },
    { 'P', u8"Right-click a knob for MIDI Learn. Double-click: back to the default. Cmd/Ctrl-click: type a value. Shift while turning: fine.", u8"" },
    { 0, nullptr, nullptr },
};
