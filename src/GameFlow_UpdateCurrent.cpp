#include "game/game_flow_funcs.h"
#include "game/game_flow_globals.h"

void GameFlow_UpdateCurrent(void)
{
    GameFlow_Update((SceneMgr *)((char *)&g_GameFlow));
}
