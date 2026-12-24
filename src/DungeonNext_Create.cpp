#include "game/dungeon_next.h"
#include "game/dungeon_next_funcs.h"
#include "game/mem_funcs.h"
#include "game/dungeon_next_globals.h"

bool DungeonNext_Create(void)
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
