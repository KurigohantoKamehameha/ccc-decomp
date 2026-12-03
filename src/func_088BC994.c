#include "game/actor.h"
int func_08827128(Actor *);
typedef struct U { char pad[0x44]; int f44; } U;
int func_088BC994(U *a, U *b)
{
    Actor *ac = Actor_FindByKind(0);
    int v;
    if (ac == 0)
        return 0;
    v = func_08827128(ac);
    if (a == 0) return v; if (b) v -= b->f44 < 0 ? 0 : b->f44; return v + a->f44;
}
