#include "game/dlist.h"

extern "C" void DList_Remove(DListNode *dListNode)
{
    dListNode->next->prev = dListNode->prev;
    dListNode->prev->next = dListNode->next;
    dListNode->prev = 0;
    dListNode->next = 0;
}
