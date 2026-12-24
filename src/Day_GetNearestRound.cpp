extern "C" {
#include "game/save.h"
#include "game/day_funcs.h"

int Day_GetNearestRound(void)
{
    int v = Day_GetRound();
    if (v != -1)
        return v;
    switch (g_Save.chapter) {
    case 0x18:
        return 2;
    case 0x20:
    case 0x21:
        return 3;
    case 0x37:
        return 6;
    }
    return 0;
}
}
