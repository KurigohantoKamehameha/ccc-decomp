#include "game/menu_input_funcs.h"
#include "game/pad_funcs.h"
#include "game/se_funcs.h"

extern "C" {
extern char g_Pad[1];

int MenuInput_SelectUpDownWrap(Selection *position, int max, int min)
{
    int result = 0;
    int old = *((int *)position);
    int next = Pad_IsMenuRepeat((PadRepeat *)g_Pad, 4);
    int prev = Pad_IsMenuRepeat((PadRepeat *)g_Pad, 2);
    if (next) {
        ++*((int *)position);
        if (*((int *)position) > max)
            *((int *)position) = min;
        result = 2;
        if (*(volatile int *)((int *)position) != old)
            Se_Play(2);
    } else if (prev) {
        --*((int *)position);
        if (*((int *)position) < 0)
            *((int *)position) = max;
        result = 1;
        if (*(volatile int *)((int *)position) != old)
            Se_Play(2);
    }
    return result;
}
}
