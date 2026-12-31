#ifndef GAME_LOAD_SCREEN_GLOBALS_H
#define GAME_LOAD_SCREEN_GLOBALS_H

#include "game/ref.h"

typedef struct LoadScreen LoadScreen;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(LoadScreen) g_LoadScreen;
extern char LoadScreen_vtable[];
#ifdef __cplusplus
}
#endif

#endif
