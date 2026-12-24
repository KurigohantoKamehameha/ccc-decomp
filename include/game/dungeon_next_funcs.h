#ifndef GAME_DUNGEON_NEXT_FUNCS_H
#define GAME_DUNGEON_NEXT_FUNCS_H

struct DungeonNext;

extern "C" {
bool DungeonNext_Create(void);
int DungeonNext_Ctor(DungeonNext *dungeonNext);
void DungeonNext_Dtor(DungeonNext *next, int f);
int DungeonNext_Get(void);
int DungeonNext_Hide(DungeonNext *next);
unsigned char DungeonNext_IsShown(DungeonNext *next);
void DungeonNext_Show(DungeonNext *next);
void DungeonNext_Update(int param_1);
}

#endif
