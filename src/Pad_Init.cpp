#include "game/pad_repeat.h"

extern "C" int sceCtrlSetSamplingMode(int);
extern "C" int sceCtrlSetSamplingCycle(int);
extern "C" void Pad_Clear(PadRepeat *);
extern "C" void Pad_SetEnabled(PadRepeat *, unsigned char, unsigned char);

extern "C" PadRepeat *Pad_Init(PadRepeat *p)
{
    unsigned char on = 1;
    sceCtrlSetSamplingMode(1);
    sceCtrlSetSamplingCycle(0);
    p->enabled = on;
    p->held = 0;
    p->masked = 0;
    Pad_Clear(p);
    Pad_SetEnabled(p, 1, 0);
    return p;
}
