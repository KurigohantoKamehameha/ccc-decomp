#include "game/dungeon_hud_funcs.h"
#include "game/task_funcs.h"
#include "game/dungeon_hud_globals.h"

void DungeonHud_Disable(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    Task_SetEnabled((Task *)g_DungeonHud, 0);
    return;
}
