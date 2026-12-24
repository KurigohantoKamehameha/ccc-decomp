#include "game/actor_funcs.h"
#include "game/chara_funcs.h"
#include "game/actor_flag_groups.h"

extern "C" {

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
