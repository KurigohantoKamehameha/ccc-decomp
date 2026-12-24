#include "game/area_funcs.h"
#include "game/flag_funcs.h"
#include "game/save.h"

extern "C" {

int Flag_GetDoor(int id)
{
    if (g_GameState.area != 0x6E)
        id = Area_GetFloor(g_GameState.area) * 10 + id + 0x12D6;
    else
        id += 0x13EA;
    return Flag_Get(id);
}
}
