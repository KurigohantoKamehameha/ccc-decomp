#ifndef GAME_GAME_OVER_GLOBALS_H
#define GAME_GAME_OVER_GLOBALS_H

#include "game/ref.h"

typedef struct GameOver GameOver;
typedef struct GameOverScene GameOverScene;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(GameOverScene) g_GameOver;
extern int g_GameOverResult;
extern REF(GameOver) g_GameOverScreen;
extern char GameOver_vtable[];
#ifdef __cplusplus
}
#endif

#endif
