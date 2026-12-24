extern "C" {
#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"
}

Actor *Actor_FindByLeader(Actor *leader)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].link;
        for (ActorLink *n = h->next; n != h; n = n->next) {
            Actor *actor = n->actor;
            if (actor->leader == leader)
                return actor;
        }
    }
    return 0;
}
