#include "game/mob.h"
#include "game/dungeon_damage.h"

#ifdef __cplusplus
extern "C" {
#endif
void *LayoutRes_Get(int, int);
struct Mob *Mob_CreateOrFail(int, void *, int, int, int);
void Mob_SetPriority(void *, int);
void Task_AddChild(void *, void *);
void Task_SetPriority(void *, int);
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
    Task_SetPriority(dungeonDamage, 7);
}
#ifdef __cplusplus
}
#endif
