#include "game/dlist.h"

extern "C" void DList_Init(DListNode *dListNode)
{
    dListNode->data = 0;
    dListNode->next = dListNode;
    dListNode->prev = dListNode;
}
