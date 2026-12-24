#ifndef GAME_TITLE_STATE_FUNCS_H
#define GAME_TITLE_STATE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void TitleState_Close(int a, int b, int c, int d);
int **TitleState_Ctor(int **arg0);
void TitleState_Dtor(void *tArg, int f);
void *TitleState_New(void);
int TitleState_Open(void);
void TitleState_Update(void);
int TitleState_UpdateClose(void);
int TitleState_UpdateOpen(int a, int b, int c, int d);
#ifdef __cplusplus
}
#endif

#endif
