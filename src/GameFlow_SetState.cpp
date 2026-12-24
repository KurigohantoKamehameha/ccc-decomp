#include "game/game_flow_funcs.h"

extern "C" int g_GameFlow;

int GameFlow_SetState(int (*fn)(void))
{
    if (fn)
        g_GameFlow = fn();
    return 1;
}
