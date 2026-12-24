#include "game/dlist.h"

extern "C" void DList_InsertAfter(DListNode *dListNode, DListNode *node)
{
    node->next = dListNode->next;
    node->prev = dListNode;
    dListNode->next->prev = node;
    dListNode->next = node;
}
