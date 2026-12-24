#include "game/dungeon_select.h"
#include "game/flag_funcs.h"

struct S0 {
    char pad0[0x7C];
    int openFlag;
};

int DungeonSelect_GetFloor(DungeonSelect *p0, int p1)
{
    int temp_a0;
    struct S0 *temp_s0;

    if ((p1 < 0) || (p1 >= p0->entryCount) ||
        ((temp_s0 = ((int)p0->entries) + (p1 * 0x90), temp_a0 = temp_s0->openFlag, (temp_a0 >= 0)) &&
            (Flag_Get(temp_a0) == 0))) {
        return 0;
    }
    return (int)temp_s0;
}
