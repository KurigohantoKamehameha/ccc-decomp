#include "game/dungeon_hud.h"
#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_hud_globals.h"

void DungeonHud_HideCounters(void)
{
    if (g_DungeonHud != 0) {
        g_DungeonHud->visible = 0;
        return;
    }
    return;
}
