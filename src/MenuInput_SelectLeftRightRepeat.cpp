#include "game/funcs.h"
extern "C" {
#include "game/pad.h"
unsigned char Pad_IsMenuRepeat(Pad *, int);
}

static inline unsigned char Released(Pad *pad, int i)
{
    return pad->btn[i].pressed == 0;
}

extern "C" int MenuInput_SelectLeftRightRepeat(int *cur, int max, int min, unsigned char sound)
{
    int r = 0;
    Pad *pad = &g_Pad;
    unsigned char down = Released(pad, 3);
    unsigned char downRepeat = Pad_IsMenuRepeat(pad, 3);
    unsigned char up = Released(pad, 5);
    unsigned char upRepeat = Pad_IsMenuRepeat(pad, 5);
    if (down | downRepeat) {
        int old = *cur;
        if (++*cur >= max + 1)
            *cur = down ? min : max;
        r = 4;
        if (old != *cur && sound == 1)
            Se_Play(2);
    } else if (up | upRepeat) {
        int old = *cur;
        if (--*cur < 0)
            *cur = up ? max : min;
        r = 3;
        if (old != *cur && sound == 1)
            Se_Play(2);
    }
    return r;
}
