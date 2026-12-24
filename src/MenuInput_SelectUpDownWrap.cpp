#include "game/funcs.h"
struct Selection;

extern "C" {
extern char g_Pad[1];
extern int Pad_IsMenuRepeat(void *, int);

int MenuInput_SelectUpDownWrap(Selection *position, int max, int min)
{
    int result = 0;
    int old = *((int *)position);
    int next = Pad_IsMenuRepeat(g_Pad, 4);
    int prev = Pad_IsMenuRepeat(g_Pad, 2);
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
