#ifndef GAME_GAME_FUNCS_H
#define GAME_GAME_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int Game_Exit(void);
void Game_Frame(void);
void Game_FrameStub(void);
void Game_InitSystem(void);
int Game_IsCatchUpStep(void);
void Game_LoadInitData(void);
void Game_LoadInitDataStub(void);
void Game_Main(void);
unsigned int Game_OnPowerEvent(unsigned int arg, unsigned int flags);
int Game_PickFileHeap(void *name);
void Game_ReleaseAll(void);
void Game_ReleaseAllStub(void);
void Game_SetCatchUpStep(int step);
void Game_SetSuspended(unsigned char suspended);
#ifdef __cplusplus
}
#endif

#endif
