#include "game/dungeon_hud.h"
#include "game/dungeon_hud_funcs.h"

extern "C" DungeonHud *g_DungeonHud;

void DungeonHud_HideCounters(void)
{
    if (g_DungeonHud != 0) {
        g_DungeonHud->visible = 0;
        return;
    }
    return;
}
