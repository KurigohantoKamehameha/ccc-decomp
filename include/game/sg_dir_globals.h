#ifndef GAME_SG_DIR_GLOBALS_H
#define GAME_SG_DIR_GLOBALS_H

#include "game/ref.h"
#include "game/asset_buffer.h"

typedef struct SgDir SgDir;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(SgDir) g_SgDir;
extern AssetBuffer g_SgDirText;
extern char SgDir_vtable[];
#ifdef __cplusplus
}
#endif

#endif
