#include "game/task.h"
#include "game/dungeon_menu_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

struct C : Task {
    int mob;
};

extern "C" C *g_DungeonMenu;

void DungeonMenu_Unload(void)
{
    if (g_DungeonMenu) {
        LayoutRes_Unload(0x31);
        Mob_Delete((Mob *)g_DungeonMenu->mob);
        delete g_DungeonMenu;
        g_DungeonMenu = 0;
    }
}
