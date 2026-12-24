#include "game/dungeon_menu.h"
#include "game/layout.h"

extern "C" DungeonMenu *g_DungeonMenu;
extern "C" int Task_SetEnabled(DungeonMenu *, int);
extern "C" void MenuIndicator_Init(void *);
extern "C" void Layout_SetPriority(Layout *, int);
extern "C" void Layout_SetLayer(Layout *, int);

extern "C" int DungeonMenu_Show(void)
{
    if (!g_DungeonMenu)
        return 0;
    Task_SetEnabled(g_DungeonMenu, 1);
    int r = 1;
    g_DungeonMenu->step = 0;
    g_DungeonMenu->helpMode = g_DungeonMenu->tab = r;
    g_DungeonMenu->tabCursor = 0;
    MenuIndicator_Init((Layout *)&g_DungeonMenu->indicator);
    Layout_SetPriority((Layout *)g_DungeonMenu->indicator, 0xB);
    Layout_SetLayer((Layout *)g_DungeonMenu->indicator, 1);
    return r;
}
