#include "game/menu_input_funcs.h"
#include "game/pad_funcs.h"
#include "game/se_funcs.h"
#include "game/pad.h"
#include "game/se_ids.h"

extern "C" {

int MenuInput_SelectUpDownWrap(Selection *position, int max, int min)
{
    int result = 0;
    int old = *((int *)position);
    int next = Pad_IsMenuRepeat((PadRepeat *)((char *)&g_Pad), 4);
    int prev = Pad_IsMenuRepeat((PadRepeat *)((char *)&g_Pad), 2);
    if (next) {
        ++*((int *)position);
        if (*((int *)position) > max)
            *((int *)position) = min;
        result = 2;
        if (*(volatile int *)((int *)position) != old)
            Se_Play(SE_CURSOR);
    } else if (prev) {
        --*((int *)position);
        if (*((int *)position) < 0)
            *((int *)position) = max;
        result = 1;
        if (*(volatile int *)((int *)position) != old)
            Se_Play(SE_CURSOR);
    }
    return result;
}
}
