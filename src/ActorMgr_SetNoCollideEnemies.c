#include "game/actor_funcs.h"

extern Actor g_ActorMgr[4];
void ActorMgr_SetNoCollideEnemies(int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].node;
        ActorLink *n;
        for (n = h->next; n != h; n = n->next) {
            Actor *a = n->actor;
            if (a->id >= 0x39 && a->id < 0x98 && !a->name[0]) {
                if (on) a->stateFlags |= ACTOR_STATE_DISABLED;
                else a->stateFlags &= ~ACTOR_STATE_DISABLED;
            }
        }
    }
}
