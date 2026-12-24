#include "game/dlist.h"

extern "C" void DList_Remove(DListNode *n)
{
    n->next->prev = n->prev;
    n->prev->next = n->next;
    n->prev = 0;
    n->next = 0;
}
