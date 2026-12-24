#include "game/game_over_funcs.h"
#include "game/game_over_globals.h"

void GameOver_Close(int arg0, int arg1, int arg2, int arg3)
{
    if (g_GameOver)
        GameOver_ReleasePack();
}
