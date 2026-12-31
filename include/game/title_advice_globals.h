#ifndef GAME_TITLE_ADVICE_GLOBALS_H
#define GAME_TITLE_ADVICE_GLOBALS_H

#include "game/ref.h"

typedef struct TitleAdvice TitleAdvice;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(TitleAdvice) g_TitleAdvice;
extern char TitleAdvice_vtable[];
#ifdef __cplusplus
}
#endif

#endif
