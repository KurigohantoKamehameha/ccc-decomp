#include "game/funcs.h"
typedef struct E { char p[0x7C]; int f7C; int f80; int f84; char p2[0x90 - 0x88]; } E;
typedef struct O2 { char p[0x304]; E *tab; int n; } O2;
E *DungeonSelect_FindNewFloor(O2 *o)
{
    int i;
    for (i = 0; i < o->n; i++) {
        E *e = &o->tab[i];
        if (Flag_Get(e->f7C) && !Flag_Get(e->f84))
            return &o->tab[i];
    }
    return 0;
}
