#include "game/funcs.h"
extern "C" int Area_GetSaveIndex();

extern "C" int Flag_SetFloorObjectInArea(int p0, int p1, int enabled)
{
    int r0 = Area_GetSaveIndex();
    int r1 = Flag_Set((((r0 + r0) + p1) + 4421), enabled);
    return r1;
}
