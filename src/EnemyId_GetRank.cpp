#include "game/enemy_id_funcs.h"

int EnemyId_GetRank(int id, int item)
{
    int ret = 0;
    int r0 = EnemyId_GetIndex(item);
    if (r0 != -1) {
        int r1 = EnemyId_GetKillCount(item);
        int r2 = EnemyId_GetRankForKills(id, r1);
        ret = r2;
    }
    return ret;
}
