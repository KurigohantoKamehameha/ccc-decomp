#ifndef GAME_MODE_SELECT_GLOBALS_H
#define GAME_MODE_SELECT_GLOBALS_H

#include "game/ref.h"

typedef struct ModeSelect ModeSelect;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(ModeSelect) g_ModeSelect;
extern char ModeSelect_vtable[];
#ifdef __cplusplus
}
#endif

#endif
