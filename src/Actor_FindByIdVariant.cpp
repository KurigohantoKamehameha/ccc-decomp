#include "game/actor_funcs.h"
#include "game/actor_flag_groups.h"

extern "C" {

Actor *Actor_FindByIdVariant(int id, int modelVariant, int variant)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].link;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (actor->id == id && actor->modelVariant == modelVariant && actor->variant == variant)
                return actor;
        }
    }
    return 0;
}
}
