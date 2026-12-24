#include "game/dungeon_hud.h"

extern "C" DungeonHud *g_DungeonHud;

extern "C" void DungeonHud_HideCounters(void)
{
    if (g_DungeonHud != 0) {
        g_DungeonHud->visible = 0;
        return;
    }
    return;
}
