#include "game/dlist.h"
#include "game/d_list_funcs.h"

void DList_Remove(DListNode *dListNode)
{
    dListNode->next->prev = dListNode->prev;
    dListNode->prev->next = dListNode->next;
    dListNode->prev = 0;
    dListNode->next = 0;
}
