#ifndef GAME_OSIOKI_GLOBALS_H
#define GAME_OSIOKI_GLOBALS_H

#include "game/ref.h"
#include "game/asset_buffer.h"

typedef struct Osioki Osioki;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(Osioki) g_Osioki;
extern int g_OsiokiChoice;
extern int g_OsiokiHp;
extern AssetBuffer g_OsiokiText;
extern char Osioki_vtable[];
#ifdef __cplusplus
}
#endif

#endif
