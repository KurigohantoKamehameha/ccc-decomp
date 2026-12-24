#include "game/d_list_funcs.h"
#include "game/fixed_pool_funcs.h"

void FixedPool_Return(char *a, FileTask *fileTask)
{
    char *b = (char *)fileTask;
    char *c = b - 12;
    DList_InsertBefore((DListNode *)(a + 8), (DListNode *)c);
}
