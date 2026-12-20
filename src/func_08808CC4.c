#include "game/funcs.h"
#include "game/protos.h"
typedef struct Actor Actor;
typedef struct Node { Actor *actor; struct Node *next, *prev; } Node;
struct Actor { char pad[12]; int order; char gap10[8]; int group; unsigned int flags; char gap20[0x8F0]; Node node; };
typedef struct { Node head; char gap[0x1C04]; } Group;
typedef struct { char pad[0x910]; Group groups[4]; } Manager;
extern Manager g_ActorMgr;
extern void func_088E419C(Node *, Node *);
void func_08808CC4(Actor *self)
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
        insert = &self->node;
        if (node != head) {
            int order = self->order;
            do {
                if (order < node->actor->order) {
                    Node *prev = node->prev;
                    if (prev != head)
                        DList_InsertAfter(&prev->actor->node, insert);
                    else
                        func_088E419C(head, insert);
                    return;
                }
                node = node->next;
            } while (node != head);
        }
        DList_InsertAfter(head, insert);
    }
}
