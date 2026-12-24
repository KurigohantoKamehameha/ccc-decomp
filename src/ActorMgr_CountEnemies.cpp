#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"

extern "C" {
int ActorMgr_CountEnemies(void)
{
    ActorLink *n;
    int c = 0;
    for (n = g_ActorMgr[1].node.next; n != &g_ActorMgr[1].node; n = n->next) {
        Actor *actor = n->actor;
        if (actor->kind == 2)
            continue;
        if (actor->kind == 3)
            continue;
        if (Actor_IsTargetable(actor, 0))
            c++;
    }
    return c;
}
}
