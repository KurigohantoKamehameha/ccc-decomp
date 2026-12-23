#include "game/funcs.h"
#include "game/protos.h"
#include "game/actor.h"
typedef struct Node { struct Actor *actor; struct Node *next, *prev; } Node;

typedef struct { Node head; char gap[0x1C04]; } Group;
typedef struct { char pad[0x910]; Group groups[4]; } Manager;
extern Manager g_ActorMgr;
extern void DList_InsertBefore(Node *, Node *);
void ActorMgr_Link(Actor *self)
{
    unsigned int flags = self->flags;
    if (flags & 0x20) {
        int group = self->group;
        Node *head;
        Node *node;
        Node *insert;
        self->flags = flags & ~0x20u;
        head = &g_ActorMgr.groups[group].head;
        node = head->next;
        insert = ((Node *)&self->node);
        if (node != head) {
            int order = self->kind;
            do {
                if (order < node->actor->kind) {
                    Node *prev = node->prev;
                    if (prev != head)
                        DList_InsertAfter(((Node *)&prev->actor->node), insert);
                    else
                        DList_InsertBefore(head, insert);
                    return;
                }
                node = node->next;
            } while (node != head);
        }
        DList_InsertAfter(head, insert);
    }
}
