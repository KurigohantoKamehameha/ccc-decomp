#ifndef GAME_MISSION_GLOBALS_H
#define GAME_MISSION_GLOBALS_H

#include "game/asset_buffer.h"

typedef struct Mission Mission;

#ifdef __cplusplus
extern "C" {
#endif
extern Mission *g_Mission;
extern AssetBuffer g_MissionText;
extern char Mission_vtable[];
#ifdef __cplusplus
}
#endif

#endif
