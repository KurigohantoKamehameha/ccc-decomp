#include "game/actor_funcs.h"
#include "game/actor_flag_groups.h"

extern "C" {

void ActorMgr_SetNoCollideEnemies(int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].node;
        ActorLink *n;
        for (n = h->next; n != h; n = n->next) {
            Actor *actor = n->actor;
            if (actor->id >= 0x39 && actor->id < 0x98 && !actor->name[0]) {
                if (on)
                    actor->stateFlags |= ACTOR_STATE_DISABLED;
                else
                    actor->stateFlags &= ~ACTOR_STATE_DISABLED;
            }
        }
    }
}
}
