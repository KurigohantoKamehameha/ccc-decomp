#include "game/game_over.h"
#include "game/game_over_funcs.h"
#include "game/game_over_globals.h"

int GameOver_IsDone(void)
{
    if (g_GameOverScreen == 0) {
        return 0;
    }
    return (g_GameOverScreen->flags & 1);
}
