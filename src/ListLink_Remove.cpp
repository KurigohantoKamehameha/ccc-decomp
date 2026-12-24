#include "game/list_node.h"

extern "C" void ListLink_Remove(ListLink *n)
{
    if (n->prev)
        n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    n->next = 0;
    n->prev = 0;
}
