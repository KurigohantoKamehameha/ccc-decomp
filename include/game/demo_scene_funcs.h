#ifndef GAME_DEMO_SCENE_FUNCS_H
#define GAME_DEMO_SCENE_FUNCS_H

struct DemoScene;

extern "C" {
void DemoScene_Close(int arg0, int arg1, int arg2, int arg3);
bool DemoScene_Create(void);
void *DemoScene_Ctor(DemoScene *demoScene);
void DemoScene_Destroy(void);
void DemoScene_DestroyTrap(void);
void DemoScene_Draw(void);
void DemoScene_Dtor(DemoScene *demoScene, int f);
int DemoScene_IsReleased(void *arg0);
int DemoScene_IsWaitDone(void *arg0);
void DemoScene_Open(void);
void DemoScene_Release(void *arg0);
void DemoScene_StartWait(DemoScene *demoScene);
int DemoScene_UpdateClose(void);
int DemoScene_UpdateOpen(int arg0, int arg1, int arg2, int arg3);
}

#endif
