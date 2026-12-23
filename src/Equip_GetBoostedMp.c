#include "game/actor.h"
int Chara_GetMaxMp(Actor *);
typedef struct U { char pad[0x44]; int f44; } U;
int Equip_GetBoostedMp(U *a, U *b)
{
    Actor *ac = Actor_FindByKind(0);
    int v;
    if (ac == 0)
        return 0;
    v = Chara_GetMaxMp(ac);
    if (a == 0) return v; if (b) v -= b->f44 < 0 ? 0 : b->f44; return v + a->f44;
}
