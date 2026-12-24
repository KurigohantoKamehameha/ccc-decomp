#ifndef GAME_GAME_OVER_SCENE_FUNCS_H
#define GAME_GAME_OVER_SCENE_FUNCS_H

typedef struct GameOverScene GameOverScene;

#ifdef __cplusplus
extern "C" {
#endif
void *GameOverScene_Ctor(GameOverScene *gameOverScene);
void GameOverScene_Dtor(GameOverScene *gameOverScene, int f);
#ifdef __cplusplus
}
#endif

#endif
