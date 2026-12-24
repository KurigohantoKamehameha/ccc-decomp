#include "game/dlist.h"

extern "C" void DList_InsertAfter(DListNode *l, DListNode *node)
{
    node->next = l->next;
    node->prev = l;
    l->next->prev = node;
    l->next = node;
}
