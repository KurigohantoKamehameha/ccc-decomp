#include "game/game_flow_funcs.h"
#include "game/game_flow_globals.h"

int GameFlow_SetState(int (*fn)(void))
{
    if (fn)
        (*(int *)&g_GameFlow) = fn();
    return 1;
}
