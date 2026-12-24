#include "game/actor_funcs.h"

extern "C" Actor g_ActorMgr[4];

Actor *Actor_FindById(int id)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].link;
        for (ActorLink *node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (actor->id == id)
                return actor;
        }
    }
    return 0;
}
