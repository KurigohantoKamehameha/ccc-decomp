#include "game/dungeon_icon_entry_funcs.h"

struct S1 {
    int id;
    int f4;
    int f8;
    int fC;
    int f10;
};

void DungeonIconEntry_Ctor(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    p0->id = -1;
    p0->f4 = -1;
    p0->f8 = 0;
    p0->fC = 0;
    p0->f10 = 0;
}
