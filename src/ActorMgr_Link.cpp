#include "game/funcs.h"
#include "game/protos.h"
#include "game/actor_funcs.h"

extern "C" {
extern Actor g_ActorMgr[4];
extern void DList_InsertAfter(ActorLink *, ActorLink *);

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
                        DList_InsertBefore(&prev->actor->node, insert);
                    else
                        DList_InsertAfter(head, insert);
                    return;
                }
                node = node->next;
            } while (node != head);
        }
        DList_InsertBefore(head, insert);
    }
}
}
