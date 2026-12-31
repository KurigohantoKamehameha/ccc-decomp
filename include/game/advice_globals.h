#ifndef GAME_ADVICE_GLOBALS_H
#define GAME_ADVICE_GLOBALS_H

#include "game/ref.h"

typedef struct Advice Advice;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(Advice) g_Advice;
extern char Advice_vtable[];
#ifdef __cplusplus
}
#endif

#endif
