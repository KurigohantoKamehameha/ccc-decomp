#ifndef GAME_LOAD_WAIT_FUNCS_H
#define GAME_LOAD_WAIT_FUNCS_H

typedef struct LoadWait LoadWait;

#ifdef __cplusplus
extern "C" {
#endif
void LoadWait_Close(void);
void *LoadWait_Ctor(LoadWait *loadWait);
void LoadWait_Destroy(void);
void LoadWait_DestroyTrap(void);
void LoadWait_Draw(void);
void LoadWait_Dtor(LoadWait *loadWait, int f);
void LoadWait_HideScreen(void *arg0);
void LoadWait_Open(void);
void LoadWait_ShowScreen(void *arg0);
void LoadWait_Update(void);
#ifdef __cplusplus
bool LoadWait_Create(int *arg0);
}
#endif

#endif
