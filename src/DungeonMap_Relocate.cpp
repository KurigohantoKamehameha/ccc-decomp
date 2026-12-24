#include "game/dungeon_map_funcs.h"

extern "C" {
struct H {
    char p[0xC];
    int flags;
    char q[4];
    int entries;
    char r[8];
    int cells;
};

void DungeonMap_Relocate(void *hArg)
{
    H *h = (H *)hArg;
    if (!h || (h->flags & 1))
        return;
    h->entries = h->entries ? h->entries + (int)&h->entries : 0;
    h->cells = h->cells ? h->cells + (int)&h->cells : 0;
    h->flags |= 1;
}
}
