#include "game/actor_funcs.h"

extern "C" {
extern Actor g_ActorMgr[4];

void ActorMgr_ClearInvisible(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].node;
        ActorLink *n;
        for (n = h->next; n != h; n = n->next)
            Actor_ClearInvisible(n->actor);
    }
}
}
