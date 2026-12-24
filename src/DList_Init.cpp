#include "game/dlist.h"

extern "C" void DList_Init(DListNode *l)
{
    l->data = 0;
    l->next = l;
    l->prev = l;
}
