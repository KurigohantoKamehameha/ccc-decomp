#include "game/funcs.h"
#include "game/save.h"
struct S1 { char pad0[0x1C]; int f1C; };
extern "C" int Area_GetFloorTextId(int);
extern "C" int Flag_GetAreaFloor(void)
{
    int r0 = Area_GetFloorTextId(g_GameState.area);
    int r1 = Flag_Get(r0);
    return r1;
}
