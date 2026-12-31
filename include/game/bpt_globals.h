#ifndef GAME_BPT_GLOBALS_H
#define GAME_BPT_GLOBALS_H

#include "game/ref.h"

typedef struct Bpt Bpt;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(Bpt) g_Bpt;
extern char Bpt_vtable[];
#ifdef __cplusplus
}
#endif

#endif
