#include "game/game_over_funcs.h"

extern "C" void *g_GameOver;

void GameOver_Close(int arg0, int arg1, int arg2, int arg3)
{
    if (g_GameOver)
        GameOver_ReleasePack();
}
