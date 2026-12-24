#ifndef GAME_GAME_OVER_STATE_FUNCS_H
#define GAME_GAME_OVER_STATE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void GameOverState_Close(int a, int b, int c, int d);
int **GameOverState_Ctor(int **arg0);
void GameOverState_Dtor(void *tArg, int f);
void *GameOverState_NewNextState(void);
int GameOverState_Open(void);
void GameOverState_Update(void);
int GameOverState_UpdateClose(void);
int GameOverState_UpdateOpen(int a, int b, int c, int d);
#ifdef __cplusplus
}
#endif

#endif
