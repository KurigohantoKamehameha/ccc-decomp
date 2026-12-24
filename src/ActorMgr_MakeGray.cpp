#include "game/actor.h"

extern "C" Actor g_ActorMgr[4];
extern "C" void Actor_MakeGray(void *);
extern "C" void ActorMgr_MakeGray(void)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].node;
        for (ActorLink *n = h->next; n != h; n = n->next) if (n->actor) Actor_MakeGray(n->actor);
    }
}
