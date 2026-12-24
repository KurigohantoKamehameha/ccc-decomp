#include "game/file_task.h"
#include "game/d_list_funcs.h"
#include "game/file_task_funcs.h"
#include "game/fixed_pool_funcs.h"
#include "game/heap_funcs.h"
#include "game/file_task_globals.h"

void FileTask_Remove(FileTask *fileTask)
{
    if (fileTask) {
        if (!(fileTask->flags & 0x10) && fileTask->data)
            Heap_FreeOrFail(Heap_Get(fileTask->heap), fileTask->data);
        fileTask->data = 0;
        DList_Remove(&fileTask->link);
        FixedPool_Return((char *)g_FileTaskPool, fileTask);
    }
}
