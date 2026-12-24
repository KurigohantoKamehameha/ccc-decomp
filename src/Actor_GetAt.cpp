#include "game/actor_funcs.h"
#include "game/actor_flag_groups.h"

Actor *Actor_GetAt(unsigned int index)
{
    int count = 0;
    for (int i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].link;
        for (ActorLink *node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (count == index)
                return actor;
            count++;
        }
    }
    return 0;
}
