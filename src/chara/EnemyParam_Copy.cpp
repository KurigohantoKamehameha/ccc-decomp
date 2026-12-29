#include "game/actor_params.h"
#include "game/enemy_param_funcs.h"
#include "game/libc_funcs.h"
#include "game/enemy_param_globals.h"

extern "C" {

int EnemyParam_Copy(EnemyParam *enemyParam, int id, int unused)
{
    short size;
    if (id < 0x96) {
        memset(enemyParam, 0, sizeof(EnemyParam));
        return 0;
    }
    size = 0x48;
    memcpy(enemyParam, g_EnemyParamTbl + (id - 0x96) * size, 0x48);
    int hp, mp;
    hp = enemyParam->baseHp;
    mp = enemyParam->baseMp;
    enemyParam->hp = hp;
    enemyParam->maxHp = hp;
    enemyParam->mp = mp;
    enemyParam->maxMp = mp;
    return 1;
}
}
