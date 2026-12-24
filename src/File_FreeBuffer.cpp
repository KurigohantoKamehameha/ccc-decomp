#include "game/file_buffer.h"
#include "game/file_funcs.h"
#include "game/heap_funcs.h"

void File_FreeBuffer(FileBuffer *fileBuffer, void *p)
{
    Heap_FreeOrFail(Heap_Get(fileBuffer->heapId), p);
}
