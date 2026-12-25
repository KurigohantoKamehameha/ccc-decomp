#ifndef GAME_FIELD_SCREEN_GLOBALS_H
#define GAME_FIELD_SCREEN_GLOBALS_H

#include "game/field_wave.h"
#include "game/screen_filter.h"

#ifdef __cplusplus
extern "C" {
#endif
extern FieldSettings g_SavedFieldState;
extern ScreenFilter g_SavedScreenFilter;
extern char g_ScreenBars[];
#ifdef __cplusplus
}
#endif

#endif
