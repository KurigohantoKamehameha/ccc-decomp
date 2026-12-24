#include "game/game_over_funcs.h"
#include "game/game_over_globals.h"

int GameOver_UpdateOpen(int arg0, int arg1, int arg2, int arg3)
{
    if (g_GameOver)
        return GameOver_LoadIfReady(g_GameOver);
    return 0;
}
