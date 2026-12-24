#include "game/dlist.h"

extern "C" void DList_InsertBefore(DListNode *l, DListNode *node)
{
    node->next = l;
    node->prev = l->prev;
    l->prev->next = node;
    l->prev = node;
}
