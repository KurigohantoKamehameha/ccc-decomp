#include "game/actor.h"

extern "C" Actor g_ActorMgr[4];
extern "C" void Actor_DeleteStepEffects(void *);
extern "C" void ActorMgr_DeleteStepEffects(void)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].node;
        for (ActorLink *n = h->next; n != h; n = n->next) if (n->actor) Actor_DeleteStepEffects(n->actor);
    }
}
