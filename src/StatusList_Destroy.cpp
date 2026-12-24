#include "game/d_list_funcs.h"
#include "game/fixed_pool_funcs.h"
#include "game/status_list_funcs.h"
#include "game/status_list_globals.h"
#include "game/status_menu_globals.h"

void StatusList_Destroy(void)
{
    if (g_StatusPool == 0) {
        return;
    }
    DList_Init((DListNode *)(&g_StatusList));
    FixedPool_Delete((void *)g_StatusPool);
    g_StatusPool = 0;
    return;
}
