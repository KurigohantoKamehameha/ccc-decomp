#include "game/area_route.h"
#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern void *g_AreaRoute;
extern int g_TaskList;
extern int AreaRoute_vtable;

void *AreaRoute_Ctor(AreaRoute *route)
{
    List_Init(route, 0);
    route->vtable = &AreaRoute_vtable;
    route->mob = 0;
    List_PushBack(g_TaskList, (int)(route));
    AreaRoute_RequestPack(route);
    g_AreaRoute = route;
    return route;
}

#ifdef __cplusplus
}
#endif
