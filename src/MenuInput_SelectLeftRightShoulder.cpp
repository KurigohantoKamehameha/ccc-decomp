extern "C" {
#include "game/pad.h"
#include "game/menu_input_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
}

static inline unsigned char Released(Pad *pad, int i)
{
    return pad->btn[i].pressed == 0;
}

int MenuInput_SelectLeftRightShoulder(int *cur, int max, int min, unsigned char wrap, unsigned char sound)
{
    int r = 0;
    int old = *cur;
    Pad *pad = &g_Pad;
    if (Released(pad, 5) == 1 || Released(pad, 6) == 1) {
        *cur = old - 1;
        if (*cur < min)
            *cur = wrap ? max : min;
        r = 3;
        if (sound && old != *cur)
            Se_Play(SE_CURSOR);
    } else if (Released(pad, 3) == 1 || Released(pad, 7) == 1) {
        *cur = old + 1;
        if (max < *cur)
            *cur = wrap ? min : max;
        r = 4;
        if (sound && old != *cur)
            Se_Play(SE_CURSOR);
    }
    return r;
}
