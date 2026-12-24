#ifndef GAME_DUNGEON_SELECT_FUNCS_H
#define GAME_DUNGEON_SELECT_FUNCS_H

typedef struct DungeonSelect DungeonSelect;
typedef struct MethodPtr MethodPtr;
typedef struct ScreenStateRef ScreenStateRef;

#ifdef __cplusplus
extern "C" {
#endif
void DungeonSelect_CallState(const void *f, DungeonSelect *dungeonSelect);
void DungeonSelect_CommitSelection(DungeonSelect *dungeonSelect);
int DungeonSelect_CountOpenFloors(int param_1);
DungeonSelect *DungeonSelect_Ctor(DungeonSelect *dungeonSelect);
void DungeonSelect_Detach(void);
void DungeonSelect_Draw(DungeonSelect *dungeonSelect);
void DungeonSelect_Dtor(DungeonSelect *dungeonSelect, int flag);
void *DungeonSelect_FindNewFloor(DungeonSelect *dungeonSelect);
int DungeonSelect_Get(void);
int DungeonSelect_GetFloorName(void *arg0, int arg1);
int DungeonSelect_GetMaxChapter(int param_1);
void *DungeonSelect_GetNewFloorChapter(int a);
unsigned int DungeonSelect_IsFloorCleared(void *arg0, int arg1);
void DungeonSelect_LoadAssets(DungeonSelect *dungeonSelect);
void DungeonSelect_LoadPack(DungeonSelect *dungeonSelect);
void DungeonSelect_RefreshFloors(char *o, int sel);
int DungeonSelect_ReleasePack(int p0);
void DungeonSelect_SetParam(void *s, const void *m);
void DungeonSelect_SetPhase(DungeonSelect *dungeonSelect, int x);
void DungeonSelect_ShowChapterParts(int arg0, int arg1);
int DungeonSelect_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void DungeonSelect_Unload(void *arg0);
void DungeonSelect_Update(DungeonSelect *dungeonSelect);
void DungeonSelect_UpdateOpen(DungeonSelect *menu);
#ifdef __cplusplus
bool DungeonSelect_IsState(void *s, MethodPtr v);
bool DungeonSelect_Open(void);
void DungeonSelect_SetState(void *s, MethodPtr v, bool b);
void DungeonSelect_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
}
#endif

#endif
