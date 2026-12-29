#ifndef GAME_DUNGEON_SELECT_GLOBALS_H
#define GAME_DUNGEON_SELECT_GLOBALS_H

#include "game/screen_state.h"

typedef struct DungeonSelect DungeonSelect;

#ifdef __cplusplus
extern "C" {
#endif
extern DungeonSelect *g_DungeonSelect;
extern ScreenStateFunc DungeonSelect_Unload_method;
extern char DungeonSelect_vtable[];
#ifdef __cplusplus
}
#endif

#endif
