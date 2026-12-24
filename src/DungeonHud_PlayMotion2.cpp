#include "game/dungeon_hud_funcs.h"
#include "game/mob_funcs.h"
#include "game/task_funcs.h"
#include "game/layout_funcs.h"
#include "game/dungeon_hud_globals.h"

extern "C" {

void DungeonHud_PlayMotion2(void)
{
    if ((*(int *)&g_DungeonHud) != 0) {
        Mob_Play((Mob *)(*(unsigned int *)((*(int *)&g_DungeonHud) + 0x48)), 0xffffffff, 2, 0);
        Task_SetEnabled((Task *)(*(int *)&g_DungeonHud), 1);
    }
    return;
}
}
