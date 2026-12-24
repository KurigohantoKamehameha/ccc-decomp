#include "game/dungeon_menu.h"

extern "C" DungeonMenu *g_DungeonMenu;

extern "C" void DungeonMenu_SetArea(int p0, int p1)
{
    if (g_DungeonMenu == 0) {
        return;
    }
    g_DungeonMenu->area = p0;
    g_DungeonMenu->f194 = p1;
    return;
}
