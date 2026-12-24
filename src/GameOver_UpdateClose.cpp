#include "game/game_over_funcs.h"

extern "C" void *g_GameOver;

int GameOver_UpdateClose(void)
{
    if (g_GameOver)
        return GameOver_IsReleased(g_GameOver);
    return 0;
}
