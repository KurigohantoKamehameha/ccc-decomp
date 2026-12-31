#ifndef GAME_TITLE_STATE_FUNCS_H
#define GAME_TITLE_STATE_FUNCS_H

#include "game/ref.h"

#ifdef __cplusplus
extern "C" {
#endif
void TitleState_Close(int unused0, int unused1, int unused2, int unused3);
REF(int) *TitleState_Ctor(REF(int) *state);
void TitleState_Dtor(void *stateArg, int mode);
void *TitleState_New(void);
int TitleState_Open(void);
void TitleState_Update(void);
int TitleState_UpdateClose(void);
int TitleState_UpdateOpen(int unused0, int unused1, int unused2, int unused3);
#ifdef __cplusplus
}
#endif

#endif
