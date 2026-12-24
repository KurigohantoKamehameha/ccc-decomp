#ifndef GAME_AREA_FUNCS_H
#define GAME_AREA_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int Area_AllowsAiRules(void);
int Area_GetBattleArea(int p0);
int Area_GetChapter(int id);
unsigned int Area_GetColor(int id);
int Area_GetFloor(int k);
int Area_GetFloorTextId(int k);
int Area_GetPakKind(int a);
int Area_GetSaveIndex(int p0);
int Area_GetStartFloor(int a);
int Area_IsDungeon(int id);
int Area_IsStoryPast(void);
void Area_SpawnEffect(int a);
int Area_UsesDungeonPaks(int a);
int Area_UsesMotionPak4(void);
int Area_UsesSecondAnkle(int a);
#ifdef __cplusplus
}
#endif

#endif
