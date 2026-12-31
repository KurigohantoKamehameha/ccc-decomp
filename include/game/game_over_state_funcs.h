#ifndef GAME_GAME_OVER_STATE_FUNCS_H
#define GAME_GAME_OVER_STATE_FUNCS_H

#include "game/ref.h"

#ifdef __cplusplus
extern "C" {
#endif
void GameOverState_Close(int unused0, int unused1, int unused2, int unused3);
REF(int) *GameOverState_Ctor(REF(int) *state);
void GameOverState_Dtor(void *stateArg, int mode);
void *GameOverState_NewNextState(void);
int GameOverState_Open(void);
void GameOverState_Update(void);
int GameOverState_UpdateClose(void);
int GameOverState_UpdateOpen(int unused0, int unused1, int unused2, int unused3);
#ifdef __cplusplus
}
#endif

#endif
