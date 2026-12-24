#include "game/game_flow_funcs.h"
#include "game/game_flow_globals.h"

void *GameFlow_Get(void)
{
    return ((char *)&g_GameFlow);
}
