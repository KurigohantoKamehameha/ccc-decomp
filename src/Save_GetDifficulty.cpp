#include "game/save.h"
#include "game/save_funcs.h"

int Save_GetDifficulty(void)
{
    return g_Save.config.difficulty;
}
