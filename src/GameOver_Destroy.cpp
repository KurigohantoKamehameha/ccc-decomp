#include "game/task.h"
#include "game/game_over_funcs.h"
extern "C" Task *g_GameOver;

void GameOver_Destroy(void)
{
    if (g_GameOver) {
        delete g_GameOver;
        g_GameOver = 0;
    }
}
