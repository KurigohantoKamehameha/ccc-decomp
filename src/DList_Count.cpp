#include "game/dlist.h"
#include "game/d_list_funcs.h"

int DList_Count(DListNode *dListNode)
{
    int n = 0;
    DListNode *p;
    for (p = dListNode->next; p != dListNode; p = p->next)
        n++;
    return n;
}
