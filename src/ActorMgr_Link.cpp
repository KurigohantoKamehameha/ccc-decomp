#include "game/actor_funcs.h"
#include "game/d_list_funcs.h"
#include "game/actor_flag_groups.h"

extern "C" {

void ActorMgr_Link(Actor *self)
{
    unsigned int flags = self->flags;
    if (flags & 0x20) {
        int group = self->group;
        ActorLink *head;
        ActorLink *node;
        ActorLink *insert;
        self->flags = flags & ~0x20u;
        head = &g_ActorMgr[group].node;
        node = head->next;
        insert = &self->node;
        if (node != head) {
            int order = self->kind;
            do {
                if (order < node->actor->kind) {
                    ActorLink *prev = node->prev;
                    if (prev != head)
                        DList_InsertBefore((DListNode *)&prev->actor->node, (DListNode *)insert);
                    else
                        DList_InsertAfter((DListNode *)head, (DListNode *)insert);
                    return;
                }
                node = node->next;
            } while (node != head);
        }
        DList_InsertBefore((DListNode *)head, (DListNode *)insert);
    }
}
}
