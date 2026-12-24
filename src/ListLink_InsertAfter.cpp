#include "game/list_node.h"

extern "C" void ListLink_InsertAfter(ListLink *n, ListLink *m)
{
    if (n->next) {
        n->next->prev = m;
        m->next = n->next;
    }
    n->next = m;
    m->prev = n;
}
