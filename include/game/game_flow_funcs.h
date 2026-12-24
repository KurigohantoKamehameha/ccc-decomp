#ifndef GAME_GAME_FLOW_FUNCS_H
#define GAME_GAME_FLOW_FUNCS_H

typedef struct GameFlow GameFlow;
typedef struct SceneMgr SceneMgr;
typedef struct ScreenState ScreenState;

#ifdef __cplusplus
extern "C" {
#endif
void GameFlow_CloseLoadState(GameFlow *gameFlow);
GameFlow *GameFlow_Ctor(GameFlow *gameFlow);
void GameFlow_Dtor(void *p, int flag);
void *GameFlow_Get(void);
void GameFlow_Init(void);
void GameFlow_InitGlobal(void);
void GameFlow_InitOnCloseStub(void);
void GameFlow_InitOnOpenedStub(void);
void *GameFlow_New(void);
void GameFlow_RequestNext(GameFlow *gameFlow);
void GameFlow_SetLoadState(ScreenState *screenState, int (*fn)(void));
void GameFlow_SetOnClose(GameFlow *gameFlow, int x);
void GameFlow_SetOnOpened(GameFlow *gameFlow, int x);
int GameFlow_SetState(int (*fn)(void));
void GameFlow_StartLoadWait(void);
void GameFlow_Update(SceneMgr *s);
void GameFlow_UpdateCurrent(void);
void GameFlow_UpdateTrap(void);
#ifdef __cplusplus
}
#endif

#endif
