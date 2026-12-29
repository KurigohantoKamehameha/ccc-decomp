#include "game/flag_funcs.h"
#include "game/dungeon_select.h"
#include "game/dungeon_select_funcs.h"

extern "C" {

unsigned int DungeonSelect_IsFloorCleared(DungeonSelect *dungeonSelect, int index)
{
    DungeonFloor *floor = DungeonSelect_GetFloor(dungeonSelect, index);
    if (floor) {
        if (floor->clearFlag < 0)
            return 1;
        if (Flag_Get(floor->clearFlag))
            return 1;
    }
    return 0;
}
}
