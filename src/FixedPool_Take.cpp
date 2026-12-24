#include "game/funcs.h"
#include "game/protos.h"
#include "game/dlist.h"

struct P {
    int n;
    int sz;
    int s8;
    DListNode *first;
};

extern "C" void *FixedPool_Take(void *pArg)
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
