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

int MenuInput_SelectUpDown(int *cur, int max, int min, unsigned char wrap)
{
    int r = 0;
    if (max <= 0)
        return r;
    int old = *cur;
    Pad *pad = &g_Pad;
    unsigned char next = Released(pad, 4);
    unsigned char nextRepeat = Pad_IsMenuRepeat((PadRepeat *)pad, 4);
    unsigned char prev = Released(pad, 2);
    unsigned char prevRepeat = Pad_IsMenuRepeat((PadRepeat *)pad, 2);
    if (next | nextRepeat) {
        if (++*cur >= max + 1)
            *cur = next ? (wrap ? min : max) : max;
        r = 2;
        if (old != *cur)
            Se_Play(SE_CURSOR);
    } else if (prev | prevRepeat) {
        if (--*cur < 0)
            *cur = prev ? (wrap ? max : min) : min;
        r = 1;
        if (old != *cur)
            Se_Play(SE_CURSOR);
    }
    return r;
}
