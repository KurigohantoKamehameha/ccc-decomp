#include "game/save.h"
#include "game/area_funcs.h"
#include "game/flag_funcs.h"

int Flag_GetAreaFloor(void)
{
    int r0 = Area_GetFloorTextId(g_GameState.area);
    int r1 = Flag_Get(r0);
    return r1;
}
