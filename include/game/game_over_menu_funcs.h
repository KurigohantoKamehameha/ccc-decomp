#ifndef GAME_GAME_OVER_MENU_FUNCS_H
#define GAME_GAME_OVER_MENU_FUNCS_H

struct GameOver;

extern "C" {
void GameOverMenu_Draw(GameOver *gameOver);
void GameOverMenu_Update(GameOver *over);
void GameOverMenu_UpdateLoad(GameOver *screen);
void GameOverMenu_UpdateMain(GameOver *gameOver);
}

#endif
