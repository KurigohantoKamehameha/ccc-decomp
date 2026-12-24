#include "game/save.h"

extern "C" int Save_GetDifficulty(void)
{
    return g_Save.config.difficulty;
}
