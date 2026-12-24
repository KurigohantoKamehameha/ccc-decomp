#include "game/area_funcs.h"
#include "game/flag_funcs.h"

void Flag_SetFloorObjectInArea(int p0, int p1, int enabled)
{
    int r0 = Area_GetSaveIndex(p0);
    Flag_Set((((r0 + r0) + p1) + 4421), enabled);
}
