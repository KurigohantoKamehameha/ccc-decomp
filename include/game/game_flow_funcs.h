#ifndef GAME_GAME_FLOW_FUNCS_H
#define GAME_GAME_FLOW_FUNCS_H

#include "game/addr.h"

typedef struct GameFlow GameFlow;
typedef struct SceneMgr SceneMgr;
typedef struct ScreenState ScreenState;

#ifdef __cplusplus
extern "C" {
#endif
void GameFlow_CloseLoadState(GameFlow *gameFlow);
GameFlow *GameFlow_Ctor(GameFlow *gameFlow);
void GameFlow_Dtor(void *gameFlow, int flag);
void *GameFlow_Get(void);
void GameFlow_Init(void);
void GameFlow_InitGlobal(void);
void GameFlow_InitOnCloseStub(void);
void GameFlow_InitOnOpenedStub(void);
void *GameFlow_New(void);
void GameFlow_RequestNext(GameFlow *gameFlow);
void GameFlow_SetLoadState(GameFlow *gameFlow, int (*fn)(void));
void GameFlow_SetOnClose(GameFlow *gameFlow, Addr callback);
void GameFlow_SetOnOpened(GameFlow *gameFlow, Addr callback);
int GameFlow_SetState(int (*fn)(void));
void GameFlow_StartLoadWait(void);
void GameFlow_Update(SceneMgr *sceneMgr);
void GameFlow_UpdateCurrent(void);
void GameFlow_UpdateTrap(void);
#ifdef __cplusplus
}
#endif

#endif
