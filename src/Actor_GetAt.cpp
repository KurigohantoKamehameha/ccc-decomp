#include "game/actor.h"

extern "C" Actor g_ActorMgr[4];
extern "C" Actor *Actor_GetAt(unsigned int idx)
{
    int k = 0;
    for (int i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].link;
        for (ActorLink *n = h->next; n != h; n = n->next) {
            Actor *d = n->actor;
            if (k == idx) return d;
            k++;
        }
    }
    return 0;
}
