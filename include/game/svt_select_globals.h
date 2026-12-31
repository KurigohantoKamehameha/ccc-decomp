#ifndef GAME_SVT_SELECT_GLOBALS_H
#define GAME_SVT_SELECT_GLOBALS_H

#include "game/ref.h"
#include "game/asset_buffer.h"

typedef struct SvtSelect SvtSelect;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(SvtSelect) g_SvtSelect;
extern AssetBuffer g_SvtSelectText;
extern char SvtSelect_vtable[];
#ifdef __cplusplus
}
#endif

#endif
