#ifndef GAME_DEMO_SCENE_FUNCS_H
#define GAME_DEMO_SCENE_FUNCS_H

#include "game/bool.h"

typedef struct DemoScene DemoScene;

#ifdef __cplusplus
extern "C" {
#endif
void DemoScene_Close(int arg0, int arg1, int arg2, int arg3);
void *DemoScene_Ctor(DemoScene *demoScene);
void DemoScene_Destroy(void);
void DemoScene_DestroyTrap(void);
void DemoScene_Draw(void);
void DemoScene_Dtor(DemoScene *demoScene, int flag);
int DemoScene_IsReleased(void *scene);
int DemoScene_IsWaitDone(void *scene);
void DemoScene_Open(void);
void DemoScene_Release(void *scene);
void DemoScene_StartWait(DemoScene *demoScene);
int DemoScene_UpdateClose(void);
int DemoScene_UpdateOpen(int arg0, int arg1, int arg2, int arg3);
#ifdef __cplusplus
bool DemoScene_Create(void);
}
#endif

#endif
