#include "game/demo_scene_funcs.h"
#include "game/demo_scene_globals.h"
#include "game/mem_funcs.h"
#include "game/scenes.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

bool DemoScene_Create(void)
{
    if (!g_DemoScene) {
        struct DemoScene *demoScene = 0;
        struct DemoScene *scene = (struct DemoScene *)Mem_New(0x50);
        if (scene) {
            DemoScene_Ctor(scene);
            demoScene = scene;
        }
        g_DemoScene = demoScene;
    }
    return g_DemoScene != 0;
}

void DemoScene_Destroy(void)
{
    if (((Task *)g_DemoScene)) {
        delete ((Task *)g_DemoScene);
        g_DemoScene = 0;
    }
}

void DemoScene_Open(void)
{
    if (g_DemoScene)
        DemoScene_StartWait((DemoScene *)g_DemoScene);
}

int DemoScene_UpdateOpen(int arg0, int arg1, int arg2, int arg3)
{
    if (g_DemoScene)
        return DemoScene_IsWaitDone(g_DemoScene);
    return 0;
}

void DemoScene_Close(int arg0, int arg1, int arg2, int arg3)
{
    if (g_DemoScene)
        DemoScene_Release(g_DemoScene);
}

int DemoScene_UpdateClose(void)
{
    if (g_DemoScene)
        return DemoScene_IsReleased(g_DemoScene);
    return 0;
}

void DemoScene_Draw(void)
{
}

void *DemoScene_Ctor(DemoScene *demoScene)
{
    Task_Ctor((Task *)demoScene, 0);
    (*(int **)((char *)demoScene + 0x44)) = (int *)&DemoScene_vtable;
    (*(int *)((char *)demoScene + 0x48)) = 0;
    (*(signed char *)((char *)demoScene + 0x4C)) = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)demoScene);
    Task_SetPriority((Task *)demoScene, 7);
    return demoScene;
}

void DemoScene_Dtor(DemoScene *demoScene, int flag)
{
    if (demoScene) {
        demoScene->vtable = DemoScene_vtable;
        Task_Dtor((Task *)demoScene, 0);
        if (flag & 1)
            Mem_Free(demoScene);
    }
}

void DemoScene_StartWait(DemoScene *demoScene)
{
    demoScene->step = 10;
}

int DemoScene_IsWaitDone(void *scene)
{
    int step;

    step = (*(int *)((char *)scene + 0x48)) - 1;
    (*(int *)((char *)scene + 0x48)) = step;
    if (step < 0) {
        return 1;
    }
    return 0;
}

void DemoScene_Release(void *scene)
{
}

int DemoScene_IsReleased(void *scene)
{
    return 1;
}
