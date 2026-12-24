#include "game/battle_cmd_funcs.h"

int BattleCmd_IsRandomAfterPrev(int p0)
{
    return ((((unsigned int)(p0 ^ 0x10) < 1) | ((unsigned int)(p0 ^ 0x11) < 1)) | ((unsigned int)(p0 ^ 0x12) < 1));
}
