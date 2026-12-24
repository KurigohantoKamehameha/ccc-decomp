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

void *DungeonSelect_FindNewFloor(DungeonSelect *dungeonSelect)
{
    int i;
    for (i = 0; i < dungeonSelect->entryCount; i++) {
        E *e = &((E *)dungeonSelect->entries)[i];
        if (Flag_Get(e->openFlag) && !Flag_Get(e->seenFlag))
            return &((E *)dungeonSelect->entries)[i];
    }
    return 0;
}
}
