#include "game/dungeon_hud.h"

extern "C" DungeonHud *g_DungeonHud;

extern "C" void DungeonHud_ShowCounters(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->visible = 0x1;
    return;
}
