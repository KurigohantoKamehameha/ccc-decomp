#include "game/task.h"
#include "game/funcs.h"

struct C : Task {
    int mob;
};

extern "C" C *g_DungeonMenu;
extern "C" void Mob_Delete(int);

extern "C" void DungeonMenu_Unload(void)
{
    if (g_DungeonMenu) {
        LayoutRes_Unload(0x31);
        Mob_Delete(g_DungeonMenu->mob);
        delete g_DungeonMenu;
        g_DungeonMenu = 0;
    }
}
