#include "game/d_list_funcs.h"
#include "game/fixed_pool_funcs.h"
#include "game/status_list_funcs.h"

extern "C" int g_StatusPool;
extern "C" char g_StatusList[];

void StatusList_Destroy(int arg0, int arg1, int arg2, int arg3)
{
    if (g_StatusPool == 0) {
        return;
    }
    DList_Init((DListNode *)(&g_StatusList));
    FixedPool_Delete((void *)g_StatusPool);
    g_StatusPool = 0;
    return;
}
