#include "game/pad_repeat.h"

extern "C" void Pad_Clear(PadRepeat *p)
{
    int i;
    for (i = 0; i < 16; i++) {
        p->buttons[i].state = 3;
        p->buttons[i].time = 0;
    }
    p->masked = 0xFFFF;
}
