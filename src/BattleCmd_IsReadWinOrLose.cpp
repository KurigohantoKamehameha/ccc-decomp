#include "game/battle_cmd_funcs.h"

int BattleCmd_IsReadWinOrLose(int p0)
{
    return ((((unsigned int)(p0 ^ 4) < 1) | ((unsigned int)(p0 ^ 5) < 1)) | ((unsigned int)(p0 ^ 6) < 1));
}
