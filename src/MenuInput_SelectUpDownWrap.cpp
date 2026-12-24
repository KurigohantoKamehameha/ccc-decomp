#include "game/funcs.h"

extern "C" {
extern char g_Pad[1];
extern int Pad_IsMenuRepeat(void *, int);

int MenuInput_SelectUpDownWrap(int *position, int max, int min)
{
    int result = 0;
    int old = *position;
    int next = Pad_IsMenuRepeat(g_Pad, 4);
    int prev = Pad_IsMenuRepeat(g_Pad, 2);
    if (next) {
        ++*position;
        if (*position > max)
            *position = min;
        result = 2;
        if (*(volatile int *)position != old)
            Se_Play(2);
    } else if (prev) {
        --*position;
        if (*position < 0)
            *position = max;
        result = 1;
        if (*(volatile int *)position != old)
            Se_Play(2);
    }
    return result;
}
}
