#include "game/save.h"

extern "C" int GameState_NextSerial(void)
{
    int v = g_GameState.serial++;
    if (!(v < 10000))
        v = 0;
    return v;
}
