#ifndef GAME_ENEMY_ID_FUNCS_H
#define GAME_ENEMY_ID_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int EnemyId_GetBand(int id);
int EnemyId_GetGroupKillCount(int id);
int EnemyId_GetGroupRank(int id, int item);
int EnemyId_GetIndex(int item);
int EnemyId_GetKillCount(int arg0);
int EnemyId_GetRank(int id, int item);
int EnemyId_GetRankForKills(int id, int n);
int EnemyId_IsGroup6FMember(int arg0);
int EnemyId_IsSkill21Target(int a);
#ifdef __cplusplus
}
#endif

#endif
