#ifndef GAME_DAY_END_GLOBALS_H
#define GAME_DAY_END_GLOBALS_H

#include "game/ref.h"
#include "game/asset_buffer.h"
#include "game/screen_state.h"

typedef struct DayEnd DayEnd;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(DayEnd) g_DayEnd;
extern AssetBuffer g_DayEndPos;
extern ScreenStateFunc DayEnd_UpdateOpen_method;
extern ScreenStateFunc DayEnd_StartOpen_method;
extern ScreenStateFunc DayEnd_Unload_method;
extern char DayEnd_vtable[];
#ifdef __cplusplus
}
#endif

#endif
