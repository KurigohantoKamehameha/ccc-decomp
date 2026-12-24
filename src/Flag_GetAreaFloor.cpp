#include "game/funcs.h"
#include "game/save.h"
extern "C" int Area_GetFloorTextId(int);

extern "C" int Flag_GetAreaFloor(void)
{
    int r0 = Area_GetFloorTextId(g_GameState.area);
    int r1 = Flag_Get(r0);
    return r1;
}
