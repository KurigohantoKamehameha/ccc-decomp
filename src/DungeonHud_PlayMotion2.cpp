#include "game/dungeon_hud_funcs.h"
#include "game/mob_funcs.h"
#include "game/task_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
extern int g_DungeonHud;

void DungeonHud_PlayMotion2(void)
{
    if (g_DungeonHud != 0) {
        Mob_Play((Mob *)(*(unsigned int *)(g_DungeonHud + 0x48)), 0xffffffff, 2, 0);
        Task_SetEnabled((Task *)g_DungeonHud, 1);
    }
    return;
}
}
