#ifndef GAME_REIZYU_GLOBALS_H
#define GAME_REIZYU_GLOBALS_H

#include "game/ref.h"

typedef struct Reizyu Reizyu;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(Reizyu) g_Reizyu;
extern char Reizyu_vtable[];
#ifdef __cplusplus
}
#endif

#endif
