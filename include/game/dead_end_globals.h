#ifndef GAME_DEAD_END_GLOBALS_H
#define GAME_DEAD_END_GLOBALS_H

#include "game/ref.h"

typedef struct DeadEnd DeadEnd;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(DeadEnd) g_DeadEnd;
extern char DeadEnd_vtable[];
#ifdef __cplusplus
}
#endif

#endif
