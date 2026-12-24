#include "game/dlist.h"
#include "game/d_list_funcs.h"

void DList_InsertBefore(DListNode *dListNode, DListNode *node)
{
    node->next = dListNode;
    node->prev = dListNode->prev;
    dListNode->prev->next = node;
    dListNode->prev = node;
}
