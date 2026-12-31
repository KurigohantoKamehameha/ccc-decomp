#ifndef GAME_PROGRESS_GLOBALS_H
#define GAME_PROGRESS_GLOBALS_H

#include "game/ref.h"
#include "game/asset_buffer.h"

typedef struct Progress Progress;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(Progress) g_Progress;
extern AssetBuffer g_ProgressText;
extern char Progress_vtable[];
#ifdef __cplusplus
}
#endif

#endif
