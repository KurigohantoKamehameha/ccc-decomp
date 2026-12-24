#ifndef GAME_DEMO_STATE_FUNCS_H
#define GAME_DEMO_STATE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void DemoState_Close(int a, int b, int c, int d);
int **DemoState_Ctor(int **arg0);
void DemoState_Dtor(void *tArg, int f);
void *DemoState_New(void);
int DemoState_Open(void);
void DemoState_Update(void);
int DemoState_UpdateClose(void);
int DemoState_UpdateOpen(int a, int b, int c, int d);
#ifdef __cplusplus
}
#endif

#endif
