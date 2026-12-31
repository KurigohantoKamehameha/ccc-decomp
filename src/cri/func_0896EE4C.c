#include "game/ref.h"

struct Node { REF(struct Node) prev; REF(struct Node) next; int f08; int f0C[6]; REF(char) buffer; int f28[6]; };
extern void func_0896EB90(struct Node *);

int func_0896EE4C(struct Node *head, int count, int size)
{
    struct Node *node = head->next;
    char *buffer = (char *)&node[count];
    int i;
    for (i = 0; i < count; i++) {
        node->prev = head;
        node->next = node + 1;
        node->buffer = size != 0 ? buffer : 0;
        node->f08 = 0;
        func_0896EB90(node);
        head = node;
        node = node->next;
        buffer += size;
    }
    head->next = 0;
    return i;
}
