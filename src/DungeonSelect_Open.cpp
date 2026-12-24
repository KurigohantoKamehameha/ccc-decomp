#include "game/funcs.h"
#include "game/dungeon_select.h"
extern "C" struct DungeonSelect *g_DungeonSelect;
extern "C" void DungeonSelect_Ctor(struct DungeonSelect *);

extern "C" bool DungeonSelect_Open(void)
{
    if (!g_DungeonSelect) {
        struct DungeonSelect *r = 0;
        struct DungeonSelect *p = (struct DungeonSelect *)Mem_New(0x320);
        if (p) {
            DungeonSelect_Ctor(p);
            r = p;
        }
        g_DungeonSelect = r;
    }
    return g_DungeonSelect != 0;
}
