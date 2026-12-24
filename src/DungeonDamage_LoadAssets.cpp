#include "game/mob.h"
#include "game/dungeon_damage.h"
#include "game/dungeon_damage_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/task_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void Task_AddChild(void *, void *);
extern void *g_RootTask;

void DungeonDamage_LoadAssets(DungeonDamage *dungeonDamage)
{
    int i;
    for (i = 0; i < 5; i++) {
        dungeonDamage->slots[i].flags = 0;
        dungeonDamage->slots[i].delay = 0;
        dungeonDamage->slots[i].mob = Mob_CreateOrFail(1, LayoutRes_Get(0x3F, 0), -1, 0, 0);
        *dungeonDamage->slots[i].mob->packs = 0x14;
        Mob_SetPriority(dungeonDamage->slots[i].mob->layout, 0);
    }
    Task_AddChild(g_RootTask, dungeonDamage);
    Task_SetPriority((Backlog *)dungeonDamage, 7);
}
#ifdef __cplusplus
}
#endif
