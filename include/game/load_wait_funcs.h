#ifndef GAME_LOAD_WAIT_FUNCS_H
#define GAME_LOAD_WAIT_FUNCS_H

struct LoadWait;

extern "C" {
void LoadWait_Close(void);
bool LoadWait_Create(int *arg0);
void *LoadWait_Ctor(LoadWait *loadWait);
void LoadWait_Destroy(void);
void LoadWait_DestroyTrap(void);
void LoadWait_Draw(void);
void LoadWait_Dtor(LoadWait *loadWait, int f);
void LoadWait_HideScreen(void *arg0);
void LoadWait_Open(void);
void LoadWait_ShowScreen(void *arg0);
void LoadWait_Update(void);
}

#endif
