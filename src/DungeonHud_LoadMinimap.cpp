#include "game/dungeon_hud_funcs.h"
#include "game/minimap_funcs.h"
#include "game/dungeon_hud_globals.h"

void DungeonHud_LoadMinimap(void)
{
    if ((*(int *)&g_DungeonHud) == 0) {
        return;
    }
    Minimap_Load((MinimapMarks *)((*(int *)&g_DungeonHud) + 336));
    return;
}
