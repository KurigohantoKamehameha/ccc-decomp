#include "game/dungeon_select_funcs.h"

struct S {
    char pad[0x30];
    char v[4];
};

void *DungeonSelect_GetNewFloorChapter(int a)
{
    S *p = (S *)DungeonSelect_FindNewFloor((DungeonSelect *)a);
    if (!p)
        return 0;
    return p->v;
}
