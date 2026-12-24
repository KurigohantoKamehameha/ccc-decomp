#include "game/list_node.h"

extern "C" ListLink *ListLink_Ctor(ListLink *n)
{
    n->prev = 0;
    n->next = 0;
    return n;
}
