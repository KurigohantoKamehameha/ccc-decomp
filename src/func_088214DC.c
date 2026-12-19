#include "game/actor_flag_groups.h"

void func_088214DC(int group, int field, unsigned int mask)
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
        ActorNode *head = &g_ActorMgr.groups[i].head;
        ActorNode *node;
        for (node = head->next; node != head; node = node->next) {
            FlagActor *actor = node->actor;
            switch (field) {
            case 0: actor->flags[0] &= ~mask; break;
            case 1: actor->flags[1] &= ~mask; break;
            case 2: actor->flags[2] &= ~mask; break;
            case 3: actor->flags[3] &= ~mask; break;
            case 4: actor->status &= ~mask; break;
            }
        }
    }
}
