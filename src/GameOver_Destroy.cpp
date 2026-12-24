#include "game/task.h"
#include "game/game_over_funcs.h"
#include "game/game_over_globals.h"

void GameOver_Destroy(void)
{
    if (((Task *)g_GameOver)) {
        delete ((Task *)g_GameOver);
        g_GameOver = 0;
    }
}
