#include "game/pad_repeat.h"

extern "C" void Pad_Clear(PadRepeat *);

extern "C" void Pad_SetEnabled(PadRepeat *p, unsigned char a, unsigned char b)
{
    if (p->enabled != a) {
        p->enabled = a;
        if (!b) {
            if (!a)
                Pad_Clear(p);
            else
                p->masked = 0xFFFF;
        }
    }
}
