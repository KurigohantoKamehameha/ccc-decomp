#include "game/d_list_funcs.h"
#include "game/fixed_pool_funcs.h"
#include "game/status_list_funcs.h"

extern "C" int g_StatusPool;
extern "C" char g_StatusList[];

void StatusList_Create(void)
{
    if (g_StatusPool != 0) {
        return;
    }
    int r0 = (int)FixedPool_New(0x20, 0xB);
    g_StatusPool = r0;
    DList_Init((DListNode *)(&g_StatusList));
    return;
}
