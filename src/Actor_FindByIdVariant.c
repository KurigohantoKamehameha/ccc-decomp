#include "game/actor_funcs.h"

extern Actor g_ActorMgr[4];
Actor *Actor_FindByIdVariant(int x, int y, int z)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].link;
        ActorLink *n;
        for (n = h->next; n != h; n = n->next) {
            Actor *a = n->actor;
            if (a->id == x && a->modelVariant == y && a->variant == z) return a;
        }
    }
    return 0;
}
