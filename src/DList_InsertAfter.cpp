#include "game/dlist.h"
#include "game/d_list_funcs.h"

void DList_InsertAfter(DListNode *dListNode, DListNode *node)
{
    node->next = dListNode->next;
    node->prev = dListNode;
    dListNode->next->prev = node;
    dListNode->next = node;
}
