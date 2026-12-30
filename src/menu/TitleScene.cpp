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
#include "game/pak_funcs.h"

bool TitleScene_Create(void)
{
    if (!g_TitleScene) {
        struct TitleScene *titleScene = 0;
        struct TitleScene *created = (struct TitleScene *)Mem_New(0x4C);
        if (created) {
            TitleScene_Ctor(created);
            titleScene = created;
        }
        g_TitleScene = titleScene;
    }
    return g_TitleScene != 0;
}

void TitleScene_Destroy(void)
{
    if (g_TitleScene) {
        delete ((Task *)g_TitleScene);
        g_TitleScene = 0;
    }
}

void TitleScene_Open(void)
{
    if (g_TitleScene)
        Title_RequestPack();
}

int TitleScene_UpdateOpen(int unused, int unused2, int unused3, int unused4)
{
    if (g_TitleScene)
        return TitleScene_IsPackReady(g_TitleScene);
    return 0;
}

void TitleScene_Close(int unused, int unused2, int unused3, int unused4)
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

void *TitleScene_Ctor(TitleScene *scene)
{
    Task_Ctor((Task *)scene, 0);
    scene->vtable = TitleScene_vtable;
    scene->step = -1;
    Task_AddChild((Task *)g_RootTask, (Task *)scene);
    Task_SetPriority((Task *)scene, 7);
    return scene;
}

void TitleScene_Dtor(TitleScene *titleScene, int flags)
{
    if (titleScene) {
        titleScene->vtable = TitleScene_vtable;
        Task_Dtor((Task *)titleScene, 0);
        if (flags & 1)
            Mem_Free(titleScene);
    }
}

int TitleScene_IsPackReady(TitleScene *titleScene)
{
    int pending = Pak_PendingCount();
    if (pending != 0) {
        return 0;
    }
    titleScene->step = 0;
    return 0x1;
}

int TitleScene_IsReleased(void *unused)
{
    return 1;
}
