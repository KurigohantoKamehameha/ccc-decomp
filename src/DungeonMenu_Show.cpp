#include "game/dungeon_menu.h"
#include "game/layout.h"
#include "game/dungeon_menu_funcs.h"
#include "game/layout_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/task_funcs.h"

extern "C" DungeonMenu *g_DungeonMenu;

int DungeonMenu_Show(void)
{
    if (!g_DungeonMenu)
        return 0;
    Task_SetEnabled((Task *)g_DungeonMenu, 1);
    int r = 1;
    g_DungeonMenu->step = 0;
    g_DungeonMenu->helpMode = g_DungeonMenu->tab = r;
    g_DungeonMenu->tabCursor = 0;
    MenuIndicator_Init((Layout *)&g_DungeonMenu->indicator);
    Layout_SetPriority((Layout *)g_DungeonMenu->indicator, 0xB);
    Layout_SetLayer((Layout *)g_DungeonMenu->indicator, 1);
    return r;
}
