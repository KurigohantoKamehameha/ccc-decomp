#include "game/area_route.h"
#include "game/area_route_funcs.h"
#include "game/task_funcs.h"
#include "game/area_route_globals.h"
#include "game/task_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int AreaRoute_vtable;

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

#ifdef __cplusplus
}
#endif
