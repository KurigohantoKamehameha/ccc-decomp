#ifndef GAME_PROGRESS_GLOBALS_H
#define GAME_PROGRESS_GLOBALS_H

#include "game/asset_buffer.h"

typedef struct Progress Progress;

#ifdef __cplusplus
extern "C" {
#endif
extern Progress *g_Progress;
extern AssetBuffer g_ProgressText;
#ifdef __cplusplus
}
#endif

#endif
