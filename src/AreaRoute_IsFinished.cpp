#include "game/area_route_funcs.h"
#include "game/area_route.h"
#include "game/area_route_globals.h"

int AreaRoute_IsFinished(void)
{
    if (g_AreaRoute == 0)
        return 1;
    if (g_AreaRoute->step >= 11)
        return 1;
    return 0;
}
