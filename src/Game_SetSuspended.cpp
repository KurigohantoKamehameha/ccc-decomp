#include "game/game_funcs.h"

extern "C" unsigned char g_GameSuspended;

void Game_SetSuspended(unsigned char x)
{
    g_GameSuspended = x;
}
