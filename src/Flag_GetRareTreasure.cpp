#include "game/area_funcs.h"
#include "game/flag_funcs.h"
#include "game/save.h"

extern "C" {

int Flag_GetRareTreasure(int id)
{
    if (id == -1)
        return 0;
    return Flag_Get(Area_GetSaveIndex(g_GameState.area) * 10 + id + 0x8E9);
}
}
