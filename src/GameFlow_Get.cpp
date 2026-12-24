#include "game/game_flow_funcs.h"

extern "C" char g_GameFlow[];

void *GameFlow_Get(void)
{
    return g_GameFlow;
}
