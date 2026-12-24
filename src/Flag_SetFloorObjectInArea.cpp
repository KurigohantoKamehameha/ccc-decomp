#include "game/funcs.h"
#include "game/area_funcs.h"

extern "C" int Flag_SetFloorObjectInArea(int p0, int p1, int enabled)
{
    int r0 = Area_GetSaveIndex(p0);
    int r1 = Flag_Set((((r0 + r0) + p1) + 4421), enabled);
    return r1;
}
