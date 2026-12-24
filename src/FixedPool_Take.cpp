#include "game/dlist.h"
#include "game/d_list_funcs.h"
#include "game/fixed_pool_funcs.h"

struct P {
    int n;
    int sz;
    int s8;
    DListNode *first;
};

void *FixedPool_Take(void *pArg)
{
    P *p = (P *)pArg;
    if (p != 0 && p->first != (DListNode *)&p->s8) {
        DListNode *n = p->first;
        void *d = n->data;
        DList_Remove(n);
        return d;
    }
    return 0;
}
