#ifndef GAME_TUTORIAL_GLOBALS_H
#define GAME_TUTORIAL_GLOBALS_H

#include "game/ref.h"

typedef struct Tutorial Tutorial;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(Tutorial) g_Tutorial;
extern REF(const char) g_TutorialNames[];
extern char Tutorial_vtable[];
#ifdef __cplusplus
}
#endif

#endif
