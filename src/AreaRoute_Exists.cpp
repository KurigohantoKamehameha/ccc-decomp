#include "game/area_route_funcs.h"

extern "C" int g_AreaRoute;

int AreaRoute_Exists(void)
{
    return g_AreaRoute != 0;
}
