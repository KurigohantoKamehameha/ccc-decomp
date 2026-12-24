#include "game/save.h"
#include "game/game_state_funcs.h"

void GameState_SetTitleFlag(void)
{
    g_GameState.flags = (g_GameState.flags | 0x200);
}
