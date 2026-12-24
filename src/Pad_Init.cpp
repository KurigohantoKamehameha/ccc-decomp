#include "game/pad_repeat.h"
#include "game/pad_funcs.h"

extern "C" int sceCtrlSetSamplingMode(int);
extern "C" int sceCtrlSetSamplingCycle(int);

PadRepeat *Pad_Init(PadRepeat *padRepeat)
{
    unsigned char on = 1;
    sceCtrlSetSamplingMode(1);
    sceCtrlSetSamplingCycle(0);
    padRepeat->enabled = on;
    padRepeat->held = 0;
    padRepeat->masked = 0;
    Pad_Clear(padRepeat);
    Pad_SetEnabled(padRepeat, 1, 0);
    return padRepeat;
}
