#include "game/funcs.h"
#include "game/dungeon_select.h"

extern "C" {
typedef struct E {
    char p[0x7C];
    int openFlag;
    int clearFlag;
    int seenFlag;
    char p2[0x90 - 0x88];
} E;

E *DungeonSelect_FindNewFloor(DungeonSelect *o)
{
    int i;
    for (i = 0; i < o->entryCount; i++) {
        E *e = &((E *)o->entries)[i];
        if (Flag_Get(e->openFlag) && !Flag_Get(e->seenFlag))
            return &((E *)o->entries)[i];
    }
    return 0;
}
}
