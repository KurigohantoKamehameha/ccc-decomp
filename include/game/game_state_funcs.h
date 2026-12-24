#ifndef GAME_GAME_STATE_FUNCS_H
#define GAME_GAME_STATE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int GameState_GetAiValue(void);
int GameState_NextSerial(void);
int GameState_Reset(void);
void GameState_Set(int arg0);
void GameState_SetAiValue(int p0);
void GameState_SetLoadFlag(void);
void GameState_SetTitleFlag(void);
#ifdef __cplusplus
}
#endif

#endif
