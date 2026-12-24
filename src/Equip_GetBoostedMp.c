#include "game/actor.h"
#include "game/equip_menu.h"
int Chara_GetMaxMp(Actor *);

int Equip_GetBoostedMp(EquipMenu *a, EquipMenu *b)
{
    Actor *ac = Actor_FindByKind(0);
    int v;
    if (ac == 0)
        return 0;
    v = Chara_GetMaxMp(ac);
    if (a == 0) return v; if (b) v -= (*(int *)&b->vtable) < 0 ? 0 : (*(int *)&b->vtable); return v + (*(int *)&a->vtable);
}
