#include "game/area_route.h"
#include "game/area_route_funcs.h"
#include "game/area_route_globals.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/pak_funcs.h"
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern char D_089BB9D8[1];
extern char D_089BB9E8[1];
extern char D_089BBA0C[1];
extern char D_089BBA34[1];
extern char D_089BBA54[];
}

void AreaRoute_Open(void)
{
    if (g_AreaRoute != 0) {
        return;
    }
    int result = (int)Mem_New(0x54);
    if (result == 0) {
        return;
    }
    AreaRoute_Ctor((AreaRoute *)result);
}

int AreaRoute_Exists(void)
{
    return g_AreaRoute != 0;
}

int AreaRoute_IsFinished(void)
{
    if (g_AreaRoute == 0)
        return 1;
    if (g_AreaRoute->step >= 11)
        return 1;
    return 0;
}

void AreaRoute_Close(void)
{
    if (g_AreaRoute == 0) {
        return;
    }
    g_AreaRoute->step = 0xC;
}

void *AreaRoute_Ctor(AreaRoute *route)
{
    Task_Ctor((Task *)route, 0);
    route->vtable = &AreaRoute_vtable;
    route->mob = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)route);
    AreaRoute_RequestPack(route);
    g_AreaRoute = route;
    return route;
}

struct T {
    char pad[0x44];
    void *vt;
    char p[0x50 - 0x48];
    char a[0x60];
    char b[4];
};

void AreaRoute_Dtor(void *route, int flags)
{
    if ((T *)route) {
        ((T *)route)->vt = AreaRoute_vtable;
        AreaRoute_ReleasePack((AreaRoute *)((T *)route));
        g_AreaRoute = 0;
        Task_Dtor((Task *)((T *)route), 0);
        if (flags & 1)
            Mem_Free((T *)route);
    }
}

void AreaRoute_RequestPack(AreaRoute *areaRoute)
{
    areaRoute->state = 0;
    areaRoute->step = 10;
    LoadScreen_SetMode(0);
    Pak_Request(D_089BB9D8, 0, -1, 0, 0);
}

typedef struct Task {
    char pad[0x1C];
    int *mode;
} Task;

void AreaRoute_LoadAssets(AreaRoute *areaRoute)
{
    float pos[4];
    int mode;
    pos[0] = 240.0f;
    pos[1] = 136.0f;
    pos[2] = 0.0f;
    TexBank_Load(D_089BB9E8, 0xFF, 0);
    LayoutRes_Load(D_089BBA0C, 0x4D, (void *)1);
    mode = 0x24;
    ResTable_Add(D_089BBA34, 0x24);
    Mob_MoveRootParts((Script *)(void *)LayoutRes_Get(0x4D, 1), (const Vec3A *)pos);
    Mob_SetFrame((Script *)(void *)LayoutRes_Get(0x4D, 1), 0xFF);
    Mob_SetPriority((Script *)(void *)LayoutRes_Get(0x4D, 1), 1);
    Task *task = (Task *)Mob_CreateOrFail(1, (Script *)(void *)LayoutRes_Get(0x4D, 1), -1, 0, 0);
    areaRoute->mob = task;
    *task->mode = mode;
}

void AreaRoute_ReleasePack(AreaRoute *areaRoute)
{
    LayoutRes_Unload(0x4D);
    TexBank_Free(0xFF);
    ResTable_Remove(0x24);
    if (!(((int)areaRoute->mob) == 0)) {
        Mob_Delete((Mob *)areaRoute->mob);
    }
    Pak_Release((int)(&D_089BBA54));
}

void AreaRoute_UpdateStub(AreaRoute *areaRoute)
{
}

void AreaRoute_Draw(AreaRoute *areaRoute)
{
    if (areaRoute->state == 10)
        Mob_Draw(((struct Mob *)areaRoute->mob)->layout, 0.0f, 0.0f, 0);
}

void AreaRoute_Update(AreaRoute *areaRoute)
{
    switch (areaRoute->state) {
    case 0:
        if (Pak_PendingCount())
            return;
        AreaRoute_LoadAssets(areaRoute);
        areaRoute->state = 10;
    case 10:
        switch (areaRoute->step) {
        case 10:
            Mob_Play(((Mob *)areaRoute->mob), -1, 0, 0);
            areaRoute->step = 11;
            break;
        case 11:
            break;
        case 12:
            Mob_Play(((Mob *)areaRoute->mob), -1, 1, 0);
            areaRoute->step = 13;
            break;
        case 13:
            if (((Mob *)areaRoute->mob)->flags & 2) {
                areaRoute->done = 1;
                areaRoute->state = 20;
                return;
            }
            break;
        }
        Mob_Update(((Mob *)areaRoute->mob));
        Mob_UpdateParts((MobLayout *)(((Mob *)areaRoute->mob)->layout), 0, 0, 0);
        if (areaRoute->step == 11)
            AreaRoute_UpdateStub(areaRoute);
        break;
    }
}
