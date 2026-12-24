#include "game/d_list_funcs.h"
#include "game/fixed_pool_funcs.h"
#include "game/mem_funcs.h"

extern "C" {
struct Pool {
    int count;
    unsigned int elem_size;
    char list[12];
};

Pool *FixedPool_New(int elem_size, int count)
{
    char *e = 0;
    struct Pool *p;
    int i;
    p = (struct Pool *)Mem_NewArray((elem_size + 0xC) * count + 0x14);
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
}
