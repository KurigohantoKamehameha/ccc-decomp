#include "game/actor.h"

extern Actor g_ActorMgr[4];
void ActorMgr_ExpireTimers(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].node;
        ActorLink *n;
        for (n = h->next; n != h; n = n->next) {
            Actor *a = n->actor;
            if ((a->flags & 0x80000000) && a->timer) a->timer = 1;
        }
    }
}
