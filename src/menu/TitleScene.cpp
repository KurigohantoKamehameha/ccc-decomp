#include "game/game_flow_funcs.h"
#include "game/logo_funcs.h"
#include "game/mem_funcs.h"
#include "game/mode_select_funcs.h"
#include "game/scenes.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/title_advice_funcs.h"
#include "game/title_funcs.h"
#include "game/title_scene_funcs.h"
#include "game/title_scene_globals.h"

extern "C" {
extern int Pak_PendingCount();
}

bool TitleScene_Create(void)
{
    if (!g_TitleScene) {
        struct TitleScene *titleScene = 0;
        struct TitleScene *p = (struct TitleScene *)Mem_New(0x4C);
        if (p) {
            TitleScene_Ctor(p);
            titleScene = p;
        }
        g_TitleScene = titleScene;
    }
    return g_TitleScene != 0;
}

void TitleScene_Destroy(void)
{
    if (((Task *)g_TitleScene)) {
        delete ((Task *)g_TitleScene);
        g_TitleScene = 0;
    }
}

void TitleScene_Open(void)
{
    if (g_TitleScene)
        Title_RequestPack();
}

int TitleScene_UpdateOpen(int arg0, int arg1, int arg2, int arg3)
{
    if (g_TitleScene)
        return TitleScene_IsPackReady((TitleScene *)g_TitleScene);
    return 0;
}

void TitleScene_Close(int arg0, int arg1, int arg2, int arg3)
{
    if (g_TitleScene)
        Title_ReleasePack();
}

int TitleScene_UpdateClose(void)
{
    if (g_TitleScene)
        return TitleScene_IsReleased(g_TitleScene);
    return 0;
}

void TitleScene_Update(TitleScene *titleScene)
{
    switch (titleScene->step) {
    case 0:
        Logo_LoadAssets();
        titleScene->step++;
        break;
    case 1:
        if (Logo_IsDone()) {
            Logo_Close();
            titleScene->step++;
        }
        break;
    case 2:
        Title_LoadAssets();
        titleScene->step++;
        break;
    case 3:
        if (Title_IsDone()) {
            Title_Close();
            if (!Title_GetResult()) {
                titleScene->step++;
                ModeSelect_Open();
            } else {
                GameFlow_RequestNext((GameFlow *)GameFlow_Get());
                titleScene->step = -1;
            }
        }
        break;
    case 4:
        if (!ModeSelect_IsOpen()) {
            TitleAdvice_Open();
            titleScene->step++;
        }
        break;
    case 5:
        if (!TitleAdvice_IsOpen()) {
            GameFlow_RequestNext((GameFlow *)GameFlow_Get());
            titleScene->step = -1;
        }
        break;
    }
}

void TitleScene_Draw(void)
{
}

void *TitleScene_Ctor(TitleScene *titleScene)
{
    Task_Ctor((Task *)titleScene, 0);
    (*(int **)((char *)titleScene + 0x44)) = (int *)&TitleScene_vtable;
    (*(int *)((char *)titleScene + 0x48)) = -1;
    Task_AddChild((Task *)g_RootTask, (Task *)titleScene);
    Task_SetPriority((Task *)titleScene, 7);
    return titleScene;
}

void TitleScene_Dtor(TitleScene *titleScene, int f)
{
    if (titleScene) {
        titleScene->vtable = TitleScene_vtable;
        Task_Dtor((Task *)titleScene, 0);
        if (f & 1)
            Mem_Free(titleScene);
    }
}

int TitleScene_IsPackReady(TitleScene *titleScene)
{
    int r0 = Pak_PendingCount();
    if (r0 != 0) {
        return 0;
    }
    titleScene->step = 0;
    return 0x1;
}

int TitleScene_IsReleased(void *arg0)
{
    return 1;
}
