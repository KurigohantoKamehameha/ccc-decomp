#include "game/actor_funcs.h"
#include "game/chara_funcs.h"
#include "game/libc_funcs.h"
#include "game/actor_flag_groups.h"

extern "C" {

Actor *Actor_FindTargetableByName(const char *name)
{
    int id = Chara_FindIdByName(name);
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if ((strcmp(actor->name, name) == 0 || id == actor->id) && Actor_IsTargetable(actor, 0))
                return actor;
        }
    }
    return 0;
}
}
