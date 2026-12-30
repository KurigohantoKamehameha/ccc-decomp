#ifndef GAME_ENEMY_ID_FUNCS_H
#define GAME_ENEMY_ID_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int EnemyId_GetBand(int id);
int EnemyId_GetGroupKillCount(int id);
int EnemyId_GetGroupRank(int id, int item);
int EnemyId_GetIndex(int item);
int EnemyId_GetKillCount(int id);
int EnemyId_GetRank(int id, int item);
int EnemyId_GetRankForKills(int id, int kills);
int EnemyId_IsGroup6FMember(int id);
int EnemyId_IsSkill21Target(int id);
#ifdef __cplusplus
}
#endif

#endif
