#ifndef GAME_FIELD_STATE_FUNCS_H
#define GAME_FIELD_STATE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void FieldState_Close(int a, int b, int c, int d);
void *FieldState_Ctor(void *arg0, int arg1);
void FieldState_Dtor(void *tArg, int f);
void *FieldState_NewNextState(void);
int FieldState_Open(void *p0Arg);
void FieldState_Update(void);
int FieldState_UpdateClose(int a, int b, int c, int d);
int FieldState_UpdateOpen(int a, int b, int c, int d);
#ifdef __cplusplus
}
#endif

#endif
