#include "game/dlist.h"

extern "C" int DList_Count(DListNode *l)
{
    int n = 0;
    DListNode *p;
    for (p = l->next; p != l; p = p->next)
        n++;
    return n;
}
