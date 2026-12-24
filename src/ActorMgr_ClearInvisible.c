#include "game/actor.h"

extern Actor g_ActorMgr[4];
void Actor_ClearInvisible(void *);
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
