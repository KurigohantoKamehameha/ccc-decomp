#include "game/save.h"

extern "C" {
extern int EnemyId_GetIndex(void);

int EnemyId_GetKillCount(int arg0)
{
    int r = -1;
    int i = EnemyId_GetIndex();
    if (i != -1)
        r = g_Save.enemyKills[i];
    return r;
}
}
