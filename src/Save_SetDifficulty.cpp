#include "game/save.h"

extern "C" void Save_SetDifficulty(int difficulty)
{
    if (difficulty < 0) {
        return;
    }
    if ((difficulty < 3) == 0) {
        return;
    }
    g_Save.config.difficulty = difficulty;
}
