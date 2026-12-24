#include "game/save.h"

extern "C" int Area_UsesMotionPak4(void)
{
    if ((g_GameState.area < 32) != 0) {
        return 0;
    }
    if ((g_GameState.area < 34) == 0) {
        return 0;
    }
    return 0x1;
}
