#include "game/actor_funcs.h"

extern "C" {
extern Actor g_ActorMgr[4];
int strcmp(const char *, const char *);

int ActorMgr_CountByName(const char *name)
{
    int n = 0;
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].node;
        ActorLink *p;
        for (p = h->next; p != h; p = p->next) {
            if (strcmp(p->actor->name, name) == 0)
                n++;
        }
    }
    return n;
}
}
