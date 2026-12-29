#include "game/dungeon_select_funcs.h"
#include "game/dungeon_select.h"
#include "game/flag_funcs.h"

struct S0 {
    char pad0[0x7C];
    int openFlag;
};

DungeonFloor *DungeonSelect_GetFloor(DungeonSelect *dungeonSelect, int index)
{
    int openFlag;
    DungeonFloor *floor;
    if (index < 0 || index >= dungeonSelect->entryCount ||
        (floor = &dungeonSelect->entries[index], openFlag = floor->openFlag,
            openFlag >= 0 && Flag_Get(openFlag) == 0)) {
        return 0;
    }
    return floor;
}
