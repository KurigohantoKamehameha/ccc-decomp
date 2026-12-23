#include "game/funcs.h"
#include "game/dungeon_select.h"
typedef struct E { char p[0x7C]; int f7C; int f80; int f84; char p2[0x90 - 0x88]; } E;

E *DungeonSelect_FindNewFloor(DungeonSelect *o)
{
    int i;
    for (i = 0; i < o->entryCount; i++) {
        E *e = &((E *)o->entries)[i];
        if (Flag_Get(e->f7C) && !Flag_Get(e->f84))
            return &((E *)o->entries)[i];
    }
    return 0;
}
