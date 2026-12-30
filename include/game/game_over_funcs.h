#ifndef GAME_GAME_OVER_FUNCS_H
#define GAME_GAME_OVER_FUNCS_H

#include "game/bool.h"

typedef struct GameOver GameOver;

#ifdef __cplusplus
extern "C" {
#endif
void GameOver_Close(int unused, int unused2, int unused3, int unused4);
void *GameOver_Ctor(GameOver *gameOver);
void GameOver_Destroy(void);
void GameOver_DestroyTrap(void);
void GameOver_Draw(void);
void GameOver_Dtor(GameOver *gameOver, int flags);
int GameOver_GetResult(void);
int GameOver_IsDone(void);
int GameOver_IsReleased(void *unused);
void GameOver_LoadAssets(void);
int GameOver_LoadIfReady(void *unused);
void GameOver_Open(void);
void GameOver_ReleasePack(void);
void GameOver_RequestPack(void);
void GameOver_SetupLayout(GameOver *gameOver);
void GameOver_Unload(void);
void GameOver_Update(void);
int GameOver_UpdateClose(void);
int GameOver_UpdateOpen(int unused, int unused2, int unused3, int unused4);
#ifdef __cplusplus
bool GameOver_Create(void);
}
#endif

#endif
