#ifndef GAME_SG_DIR_GLOBALS_H
#define GAME_SG_DIR_GLOBALS_H

#include "game/asset_buffer.h"

typedef struct SgDir SgDir;

#ifdef __cplusplus
extern "C" {
#endif
extern SgDir *g_SgDir;
extern AssetBuffer g_SgDirText;
#ifdef __cplusplus
}
#endif

#endif
