extern "C" {
#include "game/pad.h"
#include "game/menu_input_funcs.h"
#include "game/pad_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
}

static inline unsigned char Released(Pad *pad, int i)
{
    return pad->btn[i].pressed == 0;
}

int MenuInput_SelectLeftRightRepeat(int *cur, int max, int min, unsigned char sound)
{
    int r = 0;
    Pad *pad = &g_Pad;
    unsigned char down = Released(pad, 3);
    unsigned char downRepeat = Pad_IsMenuRepeat((PadRepeat *)pad, 3);
    unsigned char up = Released(pad, 5);
    unsigned char upRepeat = Pad_IsMenuRepeat((PadRepeat *)pad, 5);
    if (down | downRepeat) {
        int old = *cur;
        if (++*cur >= max + 1)
            *cur = down ? min : max;
        r = 4;
        if (old != *cur && sound == 1)
            Se_Play(SE_CURSOR);
    } else if (up | upRepeat) {
        int old = *cur;
        if (--*cur < 0)
            *cur = up ? max : min;
        r = 3;
        if (old != *cur && sound == 1)
            Se_Play(SE_CURSOR);
    }
    return r;
}
