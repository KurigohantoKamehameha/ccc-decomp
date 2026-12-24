#include "game/dlist.h"

extern "C" void DList_InsertBefore(DListNode *dListNode, DListNode *node)
{
    node->next = dListNode;
    node->prev = dListNode->prev;
    dListNode->prev->next = node;
    dListNode->prev = node;
}
