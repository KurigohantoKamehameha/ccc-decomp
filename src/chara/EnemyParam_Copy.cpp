#include "game/enemy_param_funcs.h"
#include "game/libc_funcs.h"
#include "game/enemy_param_globals.h"

extern "C" {

int EnemyParam_Copy(EnemyParam *enemyParam, int arg1, int arg2)
{
    short temp_a0;
    short temp_a1;
    if (arg1 < 0x96) {
        memset(enemyParam, 0, 0x58);
        return 0;
    }
    temp_a0 = 0x48;
    memcpy(enemyParam, (const void *)(g_EnemyParamTbl + ((arg1 - 0x96) * temp_a0)), 0x48);
    temp_a0 = *((short *)(((signed char *)enemyParam) + 0x10));
    temp_a1 = *((short *)(((signed char *)enemyParam) + 0x12));
    *((int *)(((signed char *)enemyParam) + 0x50)) = (int)temp_a0;
    *((int *)(((signed char *)enemyParam) + 0x48)) = (int)temp_a0;
    *((int *)(((signed char *)enemyParam) + 0x54)) = (int)temp_a1;
    *((int *)(((signed char *)enemyParam) + 0x4C)) = (int)temp_a1;
    return 1;
}
}
