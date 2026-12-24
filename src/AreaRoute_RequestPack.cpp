#include "game/area_route.h"
#include "game/area_route_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/pak_funcs.h"

extern "C" char D_089BB9D8[1];

void AreaRoute_RequestPack(AreaRoute *areaRoute)
{
    areaRoute->state = 0;
    areaRoute->step = 10;
    LoadScreen_SetMode(0);
    Pak_Request(D_089BB9D8, 0, -1, 0, 0);
}
