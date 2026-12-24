#ifndef GAME_DAY_END_GLOBALS_H
#define GAME_DAY_END_GLOBALS_H

#include "game/asset_buffer.h"
#include "game/screen_state.h"

typedef struct DayEnd DayEnd;

#ifdef __cplusplus
extern "C" {
#endif
extern DayEnd *g_DayEnd;
extern AssetBuffer g_DayEndPos;
extern ScreenStateFunc D_089BBBC0;
extern ScreenStateFunc D_089BBBD0;
extern ScreenStateFunc D_089BBBE0;
extern char DayEnd_vtable[];
#ifdef __cplusplus
}
#endif

#endif
