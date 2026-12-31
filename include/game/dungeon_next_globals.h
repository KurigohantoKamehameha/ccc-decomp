#ifndef GAME_DUNGEON_NEXT_GLOBALS_H
#define GAME_DUNGEON_NEXT_GLOBALS_H

#include "game/ref.h"

typedef struct DungeonNext DungeonNext;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(DungeonNext) g_DungeonNext;
extern char DungeonNext_vtable[];
#ifdef __cplusplus
}
#endif

#endif
