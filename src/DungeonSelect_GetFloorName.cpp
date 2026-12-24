#include "game/dungeon_select_funcs.h"
#include "game/libc_funcs.h"

extern "C" int DungeonSelect_GetFloor();

int DungeonSelect_GetFloorName(void *arg0, int arg1)
{
    int r0 = DungeonSelect_GetFloor();
    if (r0 == 0) {
        return 0;
    }
    int r1 = strlen((const char *)r0);
    if (r1 <= 0) {
        return 0;
    }
    return r0;
}
