#include "game/funcs.h"
#include "game/protos.h"
#include "game/file_task.h"
extern "C" void *g_FileTaskPool;
extern "C" void FixedPool_Return(void *, FileTask *);

extern "C" void FileTask_Remove(FileTask *fileTask)
{
    if (fileTask) {
        if (!(fileTask->flags & 0x10) && fileTask->data)
            Heap_FreeOrFail(Heap_Get(fileTask->heap), fileTask->data);
        fileTask->data = 0;
        DList_Remove(&fileTask->link);
        FixedPool_Return(g_FileTaskPool, fileTask);
    }
}
