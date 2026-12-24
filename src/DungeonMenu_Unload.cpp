#include "game/task.h"
#include "game/dungeon_menu_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/dungeon_menu_globals.h"

struct C : Task {
    int mob;
};

void DungeonMenu_Unload(void)
{
    if (((C *)g_DungeonMenu)) {
        LayoutRes_Unload(0x31);
        Mob_Delete((Mob *)((C *)g_DungeonMenu)->mob);
        delete ((C *)g_DungeonMenu);
        g_DungeonMenu = 0;
    }
}
