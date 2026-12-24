#include "game/d_list_funcs.h"
#include "game/status_list_funcs.h"

extern "C" int g_StatusPool;
extern "C" int FixedPool_Return(int, int);

int StatusList_Remove(int p0)
{
    DList_Remove((DListNode *)(p0 + 20));
    int r1 = FixedPool_Return(g_StatusPool, p0);
    return r1;
}
