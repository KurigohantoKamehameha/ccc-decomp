#include "game/save.h"
#include "game/area_funcs.h"
#include "game/flag_funcs.h"

int Flag_GetFloorObject(int p0)
{
    int r0 = Area_GetSaveIndex(g_GameState.area);
    int r1 = Flag_Get((((r0 + r0) + p0) + 4421));
    return r1;
}
