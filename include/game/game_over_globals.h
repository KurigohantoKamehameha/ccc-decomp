#ifndef GAME_GAME_OVER_GLOBALS_H
#define GAME_GAME_OVER_GLOBALS_H

typedef struct GameOver GameOver;
typedef struct GameOverScene GameOverScene;

#ifdef __cplusplus
extern "C" {
#endif
extern GameOverScene *g_GameOver;
extern int g_GameOverResult;
extern GameOver *g_GameOverScreen;
extern char GameOver_vtable[];
#ifdef __cplusplus
}
#endif

#endif
