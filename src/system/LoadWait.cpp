#include "game/game_flow_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/load_wait_funcs.h"
#include "game/load_wait_globals.h"
#include "game/mem_funcs.h"
#include "game/scenes.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

extern "C" {
extern int Pak_PendingCount();
}

bool LoadWait_Create(int *arg0)
{
    if (!g_LoadWait) {
        struct LoadWait *loadWait = 0;
        struct LoadWait *p = (struct LoadWait *)Mem_New(0x48);
        if (p) {
            LoadWait_Ctor(p);
            loadWait = p;
        }
        g_LoadWait = loadWait;
    }
    return g_LoadWait != 0;
}

void LoadWait_Destroy(void)
{
    if (((Task *)g_LoadWait)) {
        delete ((Task *)g_LoadWait);
        g_LoadWait = 0;
    }
}

void LoadWait_Open(void)
{
    if (g_LoadWait)
        LoadWait_ShowScreen(g_LoadWait);
}

void LoadWait_Close(void)
{
    if (g_LoadWait)
        LoadWait_HideScreen(g_LoadWait);
}

void LoadWait_Update(void)
{
    int r0 = Pak_PendingCount();
    if (r0 != 0) {
        return;
    }
    int r1 = (int)GameFlow_Get();
    GameFlow_CloseLoadState((GameFlow *)r1);
}

void LoadWait_Draw(void)
{
}

void *LoadWait_Ctor(LoadWait *loadWait)
{
    Task_Ctor((Task *)loadWait, 0);
    (*(int **)((char *)loadWait + 0x44)) = (int *)&LoadWait_vtable;
    Task_AddChild((Task *)g_RootTask, (Task *)loadWait);
    Task_SetPriority((Task *)loadWait, 7);
    return loadWait;
}

void LoadWait_Dtor(LoadWait *loadWait, int f)
{
    if (loadWait) {
        loadWait->vtable = LoadWait_vtable;
        Task_Dtor((Task *)loadWait, 0);
        if (f & 1)
            Mem_Free(loadWait);
    }
}

void LoadWait_ShowScreen(void *arg0)
{
    LoadScreen_SetMode(1);
}

void LoadWait_HideScreen(void *arg0)
{
    LoadScreen_SetMode(0);
}
