#include "game/funcs.h"
#include "game/protos.h"
#include "game/file_task.h"
extern "C" void *g_FileTaskPool;
extern "C" void FixedPool_Return(void *, FileTask *);

extern "C" void FileTask_Remove(FileTask *f)
{
    if (f) {
        if (!(f->flags & 0x10) && f->data)
            Heap_FreeOrFail(Heap_Get(f->heap), f->data);
        f->data = 0;
        DList_Remove(&f->link);
        FixedPool_Return(g_FileTaskPool, f);
    }
}
