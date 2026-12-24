#include "game/save.h"
#include "game/area_funcs.h"
#include "game/flag_funcs.h"

void Flag_SetFloorObject(int p0, int enabled)
{
    int r0 = Area_GetSaveIndex(g_GameState.area);
    Flag_Set((((r0 + r0) + p0) + 4421), enabled);
}
