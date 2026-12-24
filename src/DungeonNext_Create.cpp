#include "game/funcs.h"
#include "game/dungeon_next.h"
extern "C" struct DungeonNext *g_DungeonNext;
extern "C" void DungeonNext_Ctor(struct DungeonNext *);

extern "C" bool DungeonNext_Create(void)
{
    if (!g_DungeonNext) {
        struct DungeonNext *r = 0;
        struct DungeonNext *p = (struct DungeonNext *)Mem_New(0xD0);
        if (p) {
            DungeonNext_Ctor(p);
            r = p;
        }
        g_DungeonNext = r;
    }
    return g_DungeonNext != 0;
}
