#include "game/dungeon_hud.h"
#include "game/dungeon_hud_funcs.h"

extern "C" DungeonHud *g_DungeonHud;

void DungeonHud_Show(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->flags = (g_DungeonHud->flags | 0x1);
    return;
}
