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
    struct FixedPool *fixedPool;
    int i;
    fixedPool = (struct FixedPool *)Mem_NewArray((elem_size + 0xC) * count + 0x14);
    DList_Init((DListNode *)fixedPool->list);
    fixedPool->count = count;
    e = (char *)fixedPool;
    fixedPool->elem_size = elem_size;
    e = (char *)fixedPool + 0x14;
    for (i = 0; i < count; i++) {
        char *d = e + 0xC;
        *(void **)e = d;
        DList_InsertBefore((DListNode *)fixedPool->list, (DListNode *)e);
        e = (char *)(elem_size + (int)e + 0xC);
    }
    return fixedPool;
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
        DListNode *node = p->first;
        void *d = node->data;
        DList_Remove(node);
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
