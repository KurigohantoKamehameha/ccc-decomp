#include "game/game_over_funcs.h"
#include "game/game_over_globals.h"

void GameOver_Open(void)
{
    if (g_GameOver)
        GameOver_RequestPack();
}
