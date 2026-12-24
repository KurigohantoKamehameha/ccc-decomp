#include "game/pad_repeat.h"

extern "C" void Pad_Clear(PadRepeat *);

extern "C" void Pad_SetEnabled(PadRepeat *padRepeat, unsigned char a, unsigned char b)
{
    if (padRepeat->enabled != a) {
        padRepeat->enabled = a;
        if (!b) {
            if (!a)
                Pad_Clear(padRepeat);
            else
                padRepeat->masked = 0xFFFF;
        }
    }
}
