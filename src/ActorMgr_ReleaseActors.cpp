#include "game/actor_funcs.h"

extern "C" {
extern Actor g_ActorMgr[4];
void Chara_ReleaseResources(void *, int);

void ActorMgr_ReleaseActors(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].link;
        ActorLink *n = h->next;
        while (n != h) {
            ActorLink *nx = n->next;
            Chara_ReleaseResources(n->actor, 1);
            n = nx;
        }
    }
}
}
