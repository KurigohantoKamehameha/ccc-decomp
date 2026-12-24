#include "game/dungeon_hud_funcs.h"
#include "game/minimap_funcs.h"

extern "C" int g_DungeonHud;

void DungeonHud_LoadMinimap(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    Minimap_Load((MinimapMarks *)(g_DungeonHud + 336));
    return;
}
