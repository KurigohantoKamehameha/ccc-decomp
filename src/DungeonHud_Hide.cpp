#include "game/dungeon_hud.h"

extern "C" DungeonHud *g_DungeonHud;

extern "C" void DungeonHud_Hide(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->flags = (g_DungeonHud->flags & -2);
    return;
}
