#include "game/game_over_funcs.h"

extern "C" void *g_GameOver;

void GameOver_Open(void)
{
    if (g_GameOver)
        GameOver_RequestPack();
}
