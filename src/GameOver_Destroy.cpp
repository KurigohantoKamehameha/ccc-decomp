#include "game/task.h"
extern "C" Task *g_GameOver;

extern "C" void GameOver_Destroy(void)
{
    if (g_GameOver) {
        delete g_GameOver;
        g_GameOver = 0;
    }
}
