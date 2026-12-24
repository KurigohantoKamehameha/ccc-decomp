#include "game/file_buffer.h"
#include "game/funcs.h"

extern "C" void File_FreeBuffer(FileBuffer *fileBuffer, void *p)
{
    Heap_FreeOrFail(Heap_Get(fileBuffer->heapId), p);
}
