#include "game/save.h"
#include "game/save_funcs.h"

void Save_SetDifficulty(int difficulty)
{
    if (difficulty < 0) {
        return;
    }
    if ((difficulty < 3) == 0) {
        return;
    }
    g_Save.config.difficulty = difficulty;
}
