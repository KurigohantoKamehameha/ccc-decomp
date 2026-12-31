#include "game/ref.h"
#include "game/addr.h"
#include "game/d_list_funcs.h"
#include "game/dlist.h"
#include "game/fixed_pool_funcs.h"
#include "game/mem_funcs.h"

struct FixedPool {
    int count;
    unsigned int elem_size;
    int listHead;
    REF(DListNode) first;
    int listTail;
};

FixedPool *FixedPool_New(int elem_size, int count)
{
    char *cursor = 0;
    struct FixedPool *fixedPool;
    int i;
    fixedPool = (struct FixedPool *)Mem_NewArray((elem_size + 0xC) * count + 0x14);
    DList_Init((DListNode *)&fixedPool->listHead);
    fixedPool->count = count;
    cursor = (char *)fixedPool;
    fixedPool->elem_size = elem_size;
    cursor = (char *)fixedPool + 0x14;
    for (i = 0; i < count; i++) {
        char *data = cursor + 0xC;
        *(REF(void) *)cursor = data;
        DList_InsertBefore((DListNode *)&fixedPool->listHead, (DListNode *)cursor);
        cursor = (char *)(elem_size + (Addr)cursor + 0xC);
    }
    return fixedPool;
}

void FixedPool_Delete(void *pool)
{
    Mem_FreeHeap3(pool);
}

void *FixedPool_Take(void *poolArg)
{
    FixedPool *pool = (FixedPool *)poolArg;
    if (pool != 0 && pool->first != (DListNode *)&pool->listHead) {
        DListNode *node = pool->first;
        void *data = node->data;
        DList_Remove(node);
        return data;
    }
    return 0;
}

void FixedPool_Return(char *pool, FileTask *fileTask)
{
    char *task = (char *)fileTask;
    char *node = task - 12;
    DList_InsertBefore((DListNode *)(pool + 8), (DListNode *)node);
}
