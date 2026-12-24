#ifndef GAME_GAME_OVER_SCENE_FUNCS_H
#define GAME_GAME_OVER_SCENE_FUNCS_H

struct GameOverScene;

extern "C" {
void *GameOverScene_Ctor(GameOverScene *gameOverScene);
void GameOverScene_Dtor(GameOverScene *gameOverScene, int f);
}

#endif
