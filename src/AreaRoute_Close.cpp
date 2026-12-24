#include "game/area_route_funcs.h"
#include "game/area_route.h"
#include "game/area_route_globals.h"

void AreaRoute_Close(void)
{
    if (g_AreaRoute == 0) {
        return;
    }
    g_AreaRoute->step = 0xC;
}
