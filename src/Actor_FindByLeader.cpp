extern "C" {
#include "game/actor_flag_groups.h"
}

extern "C" Actor *Actor_FindByLeader(int k)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].link;
        for (ActorLink *n = h->next; n != h; n = n->next) {
            Actor *d = n->actor;
            if ((int)d->leader == k) return d;
        }
    }
    return 0;
}
