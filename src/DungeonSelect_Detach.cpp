#include "game/dungeon_select.h"
#include "game/dungeon_select_funcs.h"
#include "game/dungeon_select_globals.h"

void DungeonSelect_Detach(void)
{
    if (g_DungeonSelect) {
        g_DungeonSelect->done = 1;
        g_DungeonSelect = 0;
    }
}
