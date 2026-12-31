#ifndef GAME_GAME_STATE_FUNCS_H
#define GAME_GAME_STATE_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
int GameState_GetAiValue(void);
int GameState_NextSerial(void);
Addr GameState_Reset(void);
void GameState_Set(int pauseMode);
void GameState_SetAiValue(int aiValue);
void GameState_SetLoadFlag(void);
void GameState_SetTitleFlag(void);
#ifdef __cplusplus
}
#endif

#endif
