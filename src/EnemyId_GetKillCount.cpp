#include "game/save.h"
#include "game/enemy_id_funcs.h"

extern "C" {
int EnemyId_GetKillCount(int arg0)
{
    int r = -1;
    int i = EnemyId_GetIndex(arg0);
    if (i != -1)
        r = g_Save.enemyKills[i];
    return r;
}
}
