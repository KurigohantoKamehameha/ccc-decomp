#ifndef GAME_DEMO_STATE_FUNCS_H
#define GAME_DEMO_STATE_FUNCS_H

#include "game/ref.h"

#ifdef __cplusplus
extern "C" {
#endif
void DemoState_Close(int a, int b, int c, int d);
REF(int) *DemoState_Ctor(REF(int) *state);
void DemoState_Dtor(void *state, int flag);
void *DemoState_New(void);
int DemoState_Open(void);
void DemoState_Update(void);
int DemoState_UpdateClose(void);
int DemoState_UpdateOpen(int a, int b, int c, int d);
#ifdef __cplusplus
}
#endif

#endif
