#include "game/d_list_funcs.h"
#include "game/pak_funcs.h"

extern "C" char g_FileTaskList[];

int Pak_PendingCount(void)
{
    return DList_Count((DListNode *)g_FileTaskList);
}
