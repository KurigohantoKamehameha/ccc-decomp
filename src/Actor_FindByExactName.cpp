#include "game/actor_funcs.h"
#include "game/libc_funcs.h"
#include "game/actor_flag_groups.h"

extern "C" {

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
