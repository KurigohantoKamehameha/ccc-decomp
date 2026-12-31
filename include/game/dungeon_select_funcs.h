#ifndef GAME_DUNGEON_SELECT_FUNCS_H
#define GAME_DUNGEON_SELECT_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct DungeonFloor DungeonFloor;
typedef struct DungeonSelect DungeonSelect;

#ifdef __cplusplus
extern "C" {
#endif
DungeonFloor *DungeonSelect_GetFloor(DungeonSelect *dungeonSelect, int index);
void DungeonSelect_CallState(const void *state, DungeonSelect *dungeonSelect);
void DungeonSelect_CommitSelection(DungeonSelect *dungeonSelect);
int DungeonSelect_CountOpenFloors(DungeonSelect *dungeonSelect);
DungeonSelect *DungeonSelect_Ctor(DungeonSelect *dungeonSelect);
void DungeonSelect_Detach(void);
void DungeonSelect_Draw(DungeonSelect *dungeonSelect);
void DungeonSelect_Dtor(DungeonSelect *dungeonSelect, int flag);
void *DungeonSelect_FindNewFloor(DungeonSelect *dungeonSelect);
Addr DungeonSelect_Get(void);
Addr DungeonSelect_GetFloorName(DungeonSelect *dungeonSelect, int index);
int DungeonSelect_GetMaxChapter(DungeonSelect *dungeonSelect);
void *DungeonSelect_GetNewFloorChapter(Addr screen);
bool DungeonSelect_IsFloorCleared(DungeonSelect *dungeonSelect, int index);
void DungeonSelect_LoadAssets(DungeonSelect *dungeonSelect);
void DungeonSelect_LoadPack(DungeonSelect *dungeonSelect);
void DungeonSelect_RefreshFloors(char *screen, int selected);
void DungeonSelect_ReleasePack(int screen);
void DungeonSelect_SetParam(void *state, const void *params);
void DungeonSelect_SetPhase(DungeonSelect *dungeonSelect, int phase);
void DungeonSelect_ShowChapterParts(DungeonSelect *dungeonSelect, int chapter);
void DungeonSelect_Unload(DungeonSelect *dungeonSelect);
void DungeonSelect_Update(DungeonSelect *dungeonSelect);
void DungeonSelect_UpdateOpen(DungeonSelect *menu);
#ifdef __cplusplus
bool DungeonSelect_IsState(ScreenState *state, ScreenStateFunc method);
bool DungeonSelect_Open(void);
void DungeonSelect_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void DungeonSelect_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool DungeonSelect_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
