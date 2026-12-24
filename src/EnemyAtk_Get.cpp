#include "game/enemy_atk_funcs.h"
#include "game/libc_funcs.h"
#include "game/enemy_atk_globals.h"

extern "C" {

unsigned int EnemyAtk_Get(unsigned int *param_1, int param_2)
{
    int new_var;
    if (param_2 < 0x96) {
        memset(param_1, 0, 0x36);
        return 0;
    }
    new_var = -0x96;
    memcpy(param_1, (void *)(g_EnemyAtkTbl + ((param_2 + new_var) * 0x36)), 0x36);
    return 1;
}
}
