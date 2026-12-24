#include "game/actor_funcs.h"
#include "game/actor_flag_groups.h"

void ActorMgr_DeleteStepEffects(void)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].node;
        for (ActorLink *n = h->next; n != h; n = n->next)
            if (n->actor)
                Actor_DeleteStepEffects(n->actor);
    }
}
