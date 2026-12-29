#ifndef GAME_LOAD_WAIT_FUNCS_H
#define GAME_LOAD_WAIT_FUNCS_H

#include "game/bool.h"

typedef struct LoadWait LoadWait;

#ifdef __cplusplus
extern "C" {
#endif
void LoadWait_Close(void);
void *LoadWait_Ctor(LoadWait *loadWait);
void LoadWait_Destroy(void);
void LoadWait_DestroyTrap(void);
void LoadWait_Draw(void);
void LoadWait_Dtor(LoadWait *loadWait, int flag);
void LoadWait_HideScreen(void *loadWait);
void LoadWait_Open(void);
void LoadWait_ShowScreen(void *loadWait);
void LoadWait_Update(void);
#ifdef __cplusplus
bool LoadWait_Create(int *arg0);
}
#endif

#endif
