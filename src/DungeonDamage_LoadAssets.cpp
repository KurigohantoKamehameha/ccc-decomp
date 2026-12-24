#include "game/mob.h"

struct E { struct Mob *mob; int flags; int p[2]; int delay; int q[7]; };
struct S { char p[0x50]; struct E e[5]; };
#ifdef __cplusplus
extern "C" {
#endif
void *LayoutRes_Get(int, int);
struct Mob *Mob_CreateOrFail(int, void *, int, int, int);
void Mob_SetPriority(void *, int);
void List_PushBack(void *, void *);
void Task_SetPriority(void *, int);
extern void *g_TaskList;
void DungeonDamage_LoadAssets(struct S *s) {
    int i;
    for (i = 0; i < 5; i++) {
        s->e[i].flags = 0;
        s->e[i].delay = 0;
        s->e[i].mob = Mob_CreateOrFail(1, LayoutRes_Get(0x3F, 0), -1, 0, 0);
        *s->e[i].mob->packs = 0x14;
        Mob_SetPriority(s->e[i].mob->layout, 0);
    }
    List_PushBack(g_TaskList, s);
    Task_SetPriority(s, 7);
}
#ifdef __cplusplus
}
#endif
