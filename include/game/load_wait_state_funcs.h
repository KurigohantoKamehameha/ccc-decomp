#ifndef GAME_LOAD_WAIT_STATE_FUNCS_H
#define GAME_LOAD_WAIT_STATE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void LoadWaitState_Close(void);
int **LoadWaitState_Ctor(int **arg0);
void LoadWaitState_Dtor(unsigned int *param_1, unsigned int param_2);
void *LoadWaitState_New(void);
int LoadWaitState_NewNextState(void);
int LoadWaitState_Open(void);
void LoadWaitState_Update(void);
int LoadWaitState_UpdateClose(void);
int LoadWaitState_UpdateOpen(void);
#ifdef __cplusplus
}
#endif

#endif
