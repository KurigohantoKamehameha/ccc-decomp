#include "game/actor_flag_groups.h"

int Actor_IsTargetable(Actor *, int);
int ActorMgr_CountEnemies(void)
{
    ActorLink *n;
    int c = 0;
    for (n = g_ActorMgr[1].node.next; n != &g_ActorMgr[1].node; n = n->next) {
        Actor *a = n->actor;
        if (a->kind == 2) continue;
        if (a->kind == 3) continue;
        if (Actor_IsTargetable(a, 0)) c++;
    }
    return c;
}
