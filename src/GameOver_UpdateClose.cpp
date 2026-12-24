#include "game/game_over_funcs.h"
#include "game/game_over_globals.h"

int GameOver_UpdateClose(void)
{
    if (g_GameOver)
        return GameOver_IsReleased(g_GameOver);
    return 0;
}
