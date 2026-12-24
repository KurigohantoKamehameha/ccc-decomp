#include "game/dungeon_hud.h"
#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_hud_globals.h"

void DungeonHud_HideStatus(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->flags = (g_DungeonHud->flags | 0x4);
    return;
}
