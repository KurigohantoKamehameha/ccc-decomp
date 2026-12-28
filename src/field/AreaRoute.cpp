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
#include "game/load_screen.h"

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
    if (g_AreaRoute->step >= AREA_ROUTE_WAITING)
        return 1;
    return 0;
}

void AreaRoute_Close(void)
{
    if (g_AreaRoute == 0) {
        return;
    }
    g_AreaRoute->step = AREA_ROUTE_START_OUTRO;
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

void AreaRoute_Dtor(void *route, int flags)
{
    if (route) {
        ((AreaRoute *)route)->vtable = AreaRoute_vtable;
        AreaRoute_ReleasePack((AreaRoute *)route);
        g_AreaRoute = 0;
        Task_Dtor((Task *)route, 0);
        if (flags & 1)
            Mem_Free(route);
    }
}

void AreaRoute_RequestPack(AreaRoute *areaRoute)
{
    areaRoute->state = AREA_ROUTE_LOADING;
    areaRoute->step = AREA_ROUTE_START_INTRO;
    LoadScreen_SetMode(LOAD_SCREEN_DELAYED);
    Pak_Request("pack/arearoute", 0, -1, 0, 0);
}

void AreaRoute_LoadAssets(AreaRoute *areaRoute)
{
    float pos[4];
    int mode;
    pos[0] = 240.0f;
    pos[1] = 136.0f;
    pos[2] = 0.0f;
    TexBank_Load("interface/arearoute/area_route.txb", 0xFF, 0);
    LayoutRes_Load("interface/arearoute/area_route_all.dat", 0x4D, (void *)1);
    mode = 0x24;
    ResTable_Add("interface/arearoute/0000.mob", 0x24);
    Mob_MoveRootParts((Script *)(void *)LayoutRes_Get(0x4D, 1), (const Vec3A *)pos);
    Mob_SetFrame((Script *)(void *)LayoutRes_Get(0x4D, 1), 0xFF);
    Mob_SetPriority((Script *)(void *)LayoutRes_Get(0x4D, 1), 1);
    Mob *mob = (Mob *)Mob_CreateOrFail(1, (Script *)(void *)LayoutRes_Get(0x4D, 1), -1, 0, 0);
    areaRoute->mob = mob;
    *mob->packs = mode;
}

void AreaRoute_ReleasePack(AreaRoute *areaRoute)
{
    LayoutRes_Unload(0x4D);
    TexBank_Free(0xFF);
    ResTable_Remove(0x24);
    if (!(((int)areaRoute->mob) == 0)) {
        Mob_Delete((Mob *)areaRoute->mob);
    }
    Pak_Release((int)("pack/arearoute.pak"));
}

void AreaRoute_UpdateStub(AreaRoute *areaRoute)
{
}

void AreaRoute_Draw(AreaRoute *areaRoute)
{
    if (areaRoute->state == AREA_ROUTE_SHOWN)
        Mob_Draw(((struct Mob *)areaRoute->mob)->layout, 0.0f, 0.0f, 0);
}

void AreaRoute_Update(AreaRoute *areaRoute)
{
    switch (areaRoute->state) {
    case AREA_ROUTE_LOADING:
        if (Pak_PendingCount())
            return;
        AreaRoute_LoadAssets(areaRoute);
        areaRoute->state = AREA_ROUTE_SHOWN;
    case AREA_ROUTE_SHOWN:
        switch (areaRoute->step) {
        case AREA_ROUTE_START_INTRO:
            Mob_Play(((Mob *)areaRoute->mob), -1, 0, 0);
            areaRoute->step = AREA_ROUTE_WAITING;
            break;
        case AREA_ROUTE_WAITING:
            break;
        case AREA_ROUTE_START_OUTRO:
            Mob_Play(((Mob *)areaRoute->mob), -1, 1, 0);
            areaRoute->step = AREA_ROUTE_OUTRO;
            break;
        case AREA_ROUTE_OUTRO:
            if (((Mob *)areaRoute->mob)->flags & MOB_ENDED) {
                areaRoute->done = 1;
                areaRoute->state = AREA_ROUTE_CLOSED;
                return;
            }
            break;
        }
        Mob_Update(((Mob *)areaRoute->mob));
        Mob_UpdateParts((MobLayout *)(((Mob *)areaRoute->mob)->layout), 0, 0, 0);
        if (areaRoute->step == AREA_ROUTE_WAITING)
            AreaRoute_UpdateStub(areaRoute);
        break;
    }
}
