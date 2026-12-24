#include "game/save.h"

extern "C" void GameState_SetLoadFlag(void)
{
    g_GameState.flags = (g_GameState.flags | 0x8000000);
}
