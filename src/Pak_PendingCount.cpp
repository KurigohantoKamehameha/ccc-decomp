#include "game/d_list_funcs.h"
#include "game/pak_funcs.h"

extern "C" char g_FileTaskList[];

void Pak_PendingCount(void)
{
    DList_Count((DListNode *)g_FileTaskList);
}
