#include "game/battle_cmd_funcs.h"

int BattleCmd_IsReadWin(int p0)
{
    return ((((unsigned int)(p0 ^ 7) < 1) | ((unsigned int)(p0 ^ 8) < 1)) | ((unsigned int)(p0 ^ 9) < 1));
}
