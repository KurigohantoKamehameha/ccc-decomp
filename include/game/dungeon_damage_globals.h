#ifndef GAME_DUNGEON_DAMAGE_GLOBALS_H
#define GAME_DUNGEON_DAMAGE_GLOBALS_H

#include "game/ref.h"

typedef struct DungeonDamage DungeonDamage;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(DungeonDamage) g_DungeonDamage;
extern char DungeonDamage_vtable[];
#ifdef __cplusplus
}
#endif

#endif
