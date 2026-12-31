#include "game/addr.h"
#include "game/game_flow_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/load_wait_funcs.h"
#include "game/load_wait_globals.h"
#include "game/mem_funcs.h"
#include "game/pak_funcs.h"
#include "game/scenes.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/load_screen.h"

bool LoadWait_Create(int *arg0)
{
    if (!g_LoadWait) {
        struct LoadWait *loadWait = 0;
        struct LoadWait *wait = (struct LoadWait *)Mem_New(0x48);
        if (wait) {
            LoadWait_Ctor(wait);
            loadWait = wait;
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
    int pending = Pak_PendingCount();
    if (pending != 0) {
        return;
    }
    Addr gameFlow = (Addr)GameFlow_Get();
    GameFlow_CloseLoadState((GameFlow *)gameFlow);
}

void LoadWait_Draw(void)
{
}

void *LoadWait_Ctor(LoadWait *loadWait)
{
    Task_Ctor((Task *)loadWait, 0);
    loadWait->vtable = LoadWait_vtable;
    Task_AddChild((Task *)g_RootTask, (Task *)loadWait);
    Task_SetPriority((Task *)loadWait, 7);
    return loadWait;
}

void LoadWait_Dtor(LoadWait *loadWait, int flag)
{
    if (loadWait) {
        loadWait->vtable = LoadWait_vtable;
        Task_Dtor((Task *)loadWait, 0);
        if (flag & 1)
            Mem_Free(loadWait);
    }
}

void LoadWait_ShowScreen(void *loadWait)
{
    LoadScreen_SetMode(LOAD_SCREEN_AT_ONCE);
}

void LoadWait_HideScreen(void *loadWait)
{
    LoadScreen_SetMode(LOAD_SCREEN_DELAYED);
}
