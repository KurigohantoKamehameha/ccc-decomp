#ifndef GAME_GAME_OVER_SCENE_FUNCS_H
#define GAME_GAME_OVER_SCENE_FUNCS_H

typedef struct GameOverScene GameOverScene;

#ifdef __cplusplus
extern "C" {
#endif
void *GameOverScene_Ctor(GameOverScene *scene);
void GameOverScene_Dtor(GameOverScene *gameOverScene, int flags);
#ifdef __cplusplus
}
#endif

#endif
