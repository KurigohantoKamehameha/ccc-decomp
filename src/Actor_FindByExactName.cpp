#include "game/actor_funcs.h"

extern "C" {
extern Actor g_ActorMgr[4];
extern int strcmp(const char *, const char *);

Actor *Actor_FindByExactName(const char *name)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].link;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (strcmp(actor->name, name) == 0)
                return actor;
        }
    }
    return 0;
}
}
