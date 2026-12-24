#include "game/save.h"

extern "C" void GameState_SetTitleFlag(void)
{
    g_GameState.flags = (g_GameState.flags | 0x200);
}
