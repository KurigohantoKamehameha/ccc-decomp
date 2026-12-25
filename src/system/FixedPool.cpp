#include "game/d_list_funcs.h"
#include "game/dlist.h"
#include "game/fixed_pool_funcs.h"
#include "game/mem_funcs.h"

struct FixedPool {
    int count;
    unsigned int elem_size;
    char list[12];
};

FixedPool *FixedPool_New(int elem_size, int count)
{
    char *e = 0;
    struct FixedPool *p;
    int i;
    p = (struct FixedPool *)Mem_NewArray((elem_size + 0xC) * count + 0x14);
    DList_Init((DListNode *)p->list);
    p->count = count;
    e = (char *)p;
    p->elem_size = elem_size;
    e = (char *)p + 0x14;
    for (i = 0; i < count; i++) {
        char *d = e + 0xC;
        *(void **)e = d;
        DList_InsertBefore((DListNode *)p->list, (DListNode *)e);
        e = (char *)(elem_size + (int)e + 0xC);
    }
    return p;
}

void FixedPool_Delete(void *p)
{
    Mem_FreeHeap3(p);
}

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

void FixedPool_Return(char *a, FileTask *fileTask)
{
    char *b = (char *)fileTask;
    char *c = b - 12;
    DList_InsertBefore((DListNode *)(a + 8), (DListNode *)c);
}
