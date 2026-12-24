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
unsigned int Game_OnPowerEvent(unsigned int param_1, unsigned int param_2);
int Game_PickFileHeap(void *v);
void Game_ReleaseAll(void);
void Game_ReleaseAllStub(void);
void Game_SetCatchUpStep(int v);
void Game_SetSuspended(unsigned char x);
#ifdef __cplusplus
}
#endif

#endif
