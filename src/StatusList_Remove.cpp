#include "game/d_list_funcs.h"
#include "game/status_list_funcs.h"
#include "game/status_menu_globals.h"

extern "C" int FixedPool_Return(int, int);

void StatusList_Remove(int p0)
{
    DList_Remove((DListNode *)(p0 + 20));
    FixedPool_Return(g_StatusPool, p0);
}
