#ifndef GAME_GAME_FLOW_FUNCS_H
#define GAME_GAME_FLOW_FUNCS_H

struct GameFlow;
struct SceneMgr;
struct ScreenState;

extern "C" {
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
int GameFlow_StartLoadWait(void);
void GameFlow_Update(SceneMgr *s);
void GameFlow_UpdateCurrent(void);
void GameFlow_UpdateTrap(void);
}

#endif
