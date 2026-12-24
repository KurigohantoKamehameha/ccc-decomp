#include "game/battle_cmd_funcs.h"

int BattleCmd_IsRandom(int p0)
{
    return ((((unsigned int)(p0 ^ 0xD) < 1) | ((unsigned int)(p0 ^ 0xE) < 1)) | ((unsigned int)(p0 ^ 0xF) < 1));
}
