#include "game/dungeon_hud_funcs.h"
#include "game/task_funcs.h"

extern "C" int g_DungeonHud;

void DungeonHud_Disable(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    Task_SetEnabled((Task *)g_DungeonHud, 0);
    return;
}
