extern "C" int EnemyId_GetIndex(int);
extern "C" int EnemyId_GetGroupKillCount(int);
extern "C" int EnemyId_GetRankForKills(int, int);
extern "C" int EnemyId_GetGroupRank(int p0, int p1){ int ret = 0x0; int r0 = EnemyId_GetIndex(p1); if (!(r0 == -1)) { int r1 = EnemyId_GetGroupKillCount(p1); int r2 = EnemyId_GetRankForKills(p0, r1); ret = r2; } return ret; }
