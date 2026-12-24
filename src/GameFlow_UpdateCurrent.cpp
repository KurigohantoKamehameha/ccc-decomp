#include "game/game_flow_funcs.h"

extern "C" char g_GameFlow[];

void GameFlow_UpdateCurrent(void)
{
    GameFlow_Update((SceneMgr *)g_GameFlow);
}
