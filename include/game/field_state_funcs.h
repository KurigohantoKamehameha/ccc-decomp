#ifndef GAME_FIELD_STATE_FUNCS_H
#define GAME_FIELD_STATE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void FieldState_Close(int a, int b, int c, int d);
void *FieldState_Ctor(void *state, int skipNext);
void FieldState_Dtor(void *state, int flags);
void *FieldState_NewNextState(void);
int FieldState_Open(void *state);
void FieldState_Update(void);
int FieldState_UpdateClose(int a, int b, int c, int d);
int FieldState_UpdateOpen(int a, int b, int c, int d);
#ifdef __cplusplus
}
#endif

#endif
