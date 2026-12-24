#ifndef GAME_GAME_OVER_MENU_FUNCS_H
#define GAME_GAME_OVER_MENU_FUNCS_H

typedef struct GameOver GameOver;

#ifdef __cplusplus
extern "C" {
#endif
void GameOverMenu_Draw(GameOver *gameOver);
void GameOverMenu_Update(GameOver *over);
void GameOverMenu_UpdateLoad(GameOver *screen);
void GameOverMenu_UpdateMain(GameOver *gameOver);
#ifdef __cplusplus
}
#endif

#endif
