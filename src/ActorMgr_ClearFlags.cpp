#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"

extern "C" {
void ActorMgr_ClearFlags(int group, int field, unsigned int mask)
{
    int i, end;
    if (group == -1) {
        i = 0;
        end = 4;
    } else {
        i = group;
        end = group + 1;
    }
    for (; i < end; ++i) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            switch (field) {
            case 0:
                actor->options &= ~mask;
                break;
            case 1:
                actor->stateFlags &= ~mask;
                break;
            case 2:
                actor->reactions &= ~mask;
                break;
            case 3:
                actor->actionFlags &= ~mask;
                break;
            case 4:
                actor->flags &= ~mask;
                break;
            }
        }
    }
}
}
