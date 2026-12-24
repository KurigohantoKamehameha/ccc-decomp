#include "game/d_list_funcs.h"
#include "game/pak_funcs.h"
#include "game/file_task_globals.h"

int Pak_PendingCount(void)
{
    return DList_Count((DListNode *)((char *)&g_FileTaskList));
}
