extern "C" int EnemyId_GetIndex(int);
extern "C" int EnemyId_GetGroupKillCount(int);
extern "C" int EnemyId_GetRankForKills(int, int);

extern "C" int EnemyId_GetGroupRank(int id, int item)
{
    int ret = 0;
    int r0 = EnemyId_GetIndex(item);
    if (r0 != -1) {
        int r1 = EnemyId_GetGroupKillCount(item);
        int r2 = EnemyId_GetRankForKills(id, r1);
        ret = r2;
    }
    return ret;
}
