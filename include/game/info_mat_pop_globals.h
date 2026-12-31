#ifndef GAME_INFO_MAT_POP_GLOBALS_H
#define GAME_INFO_MAT_POP_GLOBALS_H

#include "game/ref.h"
#include "game/asset_buffer.h"

typedef struct InfoMatPop InfoMatPop;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(InfoMatPop) g_InfoMatPop;
extern AssetBuffer g_InfoMatPopText;
extern char InfoMatPop_vtable[];
#ifdef __cplusplus
}
#endif

#endif
