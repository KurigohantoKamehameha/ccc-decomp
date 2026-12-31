#ifndef GAME_ASSET_TABLE_GLOBALS_H
#define GAME_ASSET_TABLE_GLOBALS_H

#include "game/ref.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_AssetCollisionCount;
extern REF(int) g_AssetCollisions;
extern int g_AssetModelCount;
extern REF(int) g_AssetModels;
#ifdef __cplusplus
}
#endif

#endif
