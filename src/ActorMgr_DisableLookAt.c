#include "game/actor.h"

extern Actor g_ActorMgr[4];
void Actor_DisableLookAt(void *); void Actor_EnableLookAt(void *);
void ActorMgr_DisableLookAt(int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].node;
        ActorLink *n;
        for (n = h->next; n != h; n = n->next) {
            if (on) Actor_DisableLookAt(n->actor);
            else Actor_EnableLookAt(n->actor);
        }
    }
}
