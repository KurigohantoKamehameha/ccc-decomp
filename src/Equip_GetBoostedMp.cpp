#include "game/actor_funcs.h"
#include "game/item_param.h"

extern "C" {
int Chara_GetMaxMp(Actor *);

int Equip_GetBoostedMp(EquipParam *equip, EquipParam *b)
{
    Actor *ac = Actor_FindByKind(0);
    int v;
    if (ac == 0)
        return 0;
    v = Chara_GetMaxMp(ac);
    if (equip == 0)
        return v;
    if (b)
        v -= b->maxMp < 0 ? 0 : b->maxMp;
    return v + equip->maxMp;
}
}
