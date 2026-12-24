#ifndef GAME_DUNGEON_SELECT_FUNCS_H
#define GAME_DUNGEON_SELECT_FUNCS_H

struct DungeonSelect;
struct MethodPtr;
struct ScreenStateRef;

extern "C" {
void DungeonSelect_CallState(const void *f, DungeonSelect *dungeonSelect);
void DungeonSelect_CommitSelection(DungeonSelect *dungeonSelect);
int DungeonSelect_CountOpenFloors(int param_1);
DungeonSelect *DungeonSelect_Ctor(DungeonSelect *dungeonSelect);
void DungeonSelect_Detach(void);
void DungeonSelect_Dtor(DungeonSelect *dungeonSelect, int flag);
void *DungeonSelect_FindNewFloor(DungeonSelect *dungeonSelect);
int DungeonSelect_Get(void);
int DungeonSelect_GetFloorName(void *arg0, int arg1);
int DungeonSelect_GetMaxChapter(int param_1);
void *DungeonSelect_GetNewFloorChapter(int a, int b, int c, int d);
unsigned int DungeonSelect_IsFloorCleared(void *arg0, int arg1);
void DungeonSelect_LoadAssets(DungeonSelect *dungeonSelect);
void DungeonSelect_LoadPack(DungeonSelect *dungeonSelect);
bool DungeonSelect_Open(void);
void DungeonSelect_RefreshFloors(char *o, int sel);
int DungeonSelect_ReleasePack(int p0);
void DungeonSelect_SetParam(void *s, const void *m);
void DungeonSelect_SetPhase(DungeonSelect *dungeonSelect, int x);
void DungeonSelect_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
void DungeonSelect_ShowChapterParts(int arg0, int arg1);
int DungeonSelect_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void DungeonSelect_Unload(void *arg0);
void DungeonSelect_Update(DungeonSelect *dungeonSelect);
void DungeonSelect_UpdateOpen(DungeonSelect *menu);
}

#endif
