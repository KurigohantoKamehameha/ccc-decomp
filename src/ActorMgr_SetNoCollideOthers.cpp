#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"

extern "C" {
void ActorMgr_SetNoCollideOthers(Actor *selected, int mode, int enabled)
{
    Actor *other = 0;
    int i;
    if (mode == 1 && selected) {
        if (selected->partner)
            other = selected->partner;
        else if (selected->leader)
            other = selected->leader;
    }
    for (i = 0; i < 4; ++i) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (enabled) {
                if (actor != selected && actor != other)
                    actor->stateFlags |= ACTOR_STATE_DISABLED;
            } else {
                actor->stateFlags &= ~ACTOR_STATE_DISABLED;
            }
        }
    }
}
}
