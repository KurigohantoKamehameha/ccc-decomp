#include "game/battle_cmd_funcs.h"

int BattleCmd_IsReadEven(int p0)
{
    return ((((unsigned int)(p0 ^ 0xA) < 1) | ((unsigned int)(p0 ^ 0xB) < 1)) | ((unsigned int)(p0 ^ 0xC) < 1));
}
