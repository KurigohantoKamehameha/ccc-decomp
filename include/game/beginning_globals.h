#ifndef GAME_BEGINNING_GLOBALS_H
#define GAME_BEGINNING_GLOBALS_H

#include "game/ref.h"

typedef struct Beginning Beginning;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(Beginning) g_Beginning;
extern char Beginning_vtable[];
#ifdef __cplusplus
}
#endif

#endif
