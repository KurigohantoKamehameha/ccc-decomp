#ifndef GAME_AREA_FUNCS_H
#define GAME_AREA_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
int Area_AllowsAiRules(void);
int Area_GetBattleArea(int areaId);
int Area_GetChapter(int id);
unsigned int Area_GetColor(int id);
int Area_GetFloor(int areaId);
int Area_GetFloorTextId(int areaId);
int Area_GetPakKind(int areaId);
int Area_GetSaveIndex(int areaId);
int Area_GetStartFloor(int areaId);
int Area_IsDungeon(Addr id);
int Area_IsStoryPast(void);
void Area_SpawnEffect(int a);
int Area_UsesDungeonPaks(int areaId);
int Area_UsesMotionPak4(void);
int Area_UsesSecondAnkle(int areaId);
#ifdef __cplusplus
}
#endif

#endif
