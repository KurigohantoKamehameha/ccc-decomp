#include "game/actor_funcs.h"
#include "game/actor_flag_groups.h"

extern "C" {

void ActorMgr_ExpireTimers(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].node;
        ActorLink *n;
        for (n = h->next; n != h; n = n->next) {
            Actor *actor = n->actor;
            if ((actor->flags & ACTOR_IN_AUTO_BATTLE) && actor->timer)
                actor->timer = 1;
        }
    }
}
}
