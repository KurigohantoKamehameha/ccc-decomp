#include "game/dlist.h"
#include "game/d_list_funcs.h"

void DList_Init(DListNode *dListNode)
{
    dListNode->data = 0;
    dListNode->next = dListNode;
    dListNode->prev = dListNode;
}
