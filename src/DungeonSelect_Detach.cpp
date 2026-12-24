#include "game/dungeon_select.h"

extern "C" DungeonSelect *g_DungeonSelect;

extern "C" void DungeonSelect_Detach(void)
{
    if (g_DungeonSelect) {
        g_DungeonSelect->done = 1;
        g_DungeonSelect = 0;
    }
}
