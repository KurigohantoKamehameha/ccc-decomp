#ifndef GAME_DUNGEON_NEXT_FUNCS_H
#define GAME_DUNGEON_NEXT_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct DungeonNext DungeonNext;

#ifdef __cplusplus
extern "C" {
#endif
Addr DungeonNext_Ctor(DungeonNext *dungeonNext);
void DungeonNext_Dtor(DungeonNext *next, int flags);
Addr DungeonNext_Get(void);
void DungeonNext_Hide(DungeonNext *next);
unsigned char DungeonNext_IsShown(DungeonNext *next);
void DungeonNext_Show(DungeonNext *next);
void DungeonNext_Update(DungeonNext *dungeonNext);
#ifdef __cplusplus
bool DungeonNext_Create(void);
}
#endif

#endif
