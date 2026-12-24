#include "game/area_route.h"

extern "C" char D_089BB9D8[1];
extern "C" void LoadScreen_SetMode(int);
extern "C" void Pak_Request(const char *, int, int, int, int);

extern "C" void AreaRoute_RequestPack(AreaRoute *areaRoute)
{
    areaRoute->state = 0;
    areaRoute->step = 10;
    LoadScreen_SetMode(0);
    Pak_Request(D_089BB9D8, 0, -1, 0, 0);
}
