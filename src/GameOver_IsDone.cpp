#include "game/game_over.h"
#include "game/game_over_funcs.h"

extern "C" GameOver *g_GameOverScreen;

int GameOver_IsDone(void)
{
    if (g_GameOverScreen == 0) {
        return 0;
    }
    return (g_GameOverScreen->flags & 1);
}
