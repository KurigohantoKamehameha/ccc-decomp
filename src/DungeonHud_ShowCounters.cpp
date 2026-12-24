#include "game/dungeon_hud.h"
#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_hud_globals.h"

void DungeonHud_ShowCounters(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->visible = 0x1;
    return;
}
