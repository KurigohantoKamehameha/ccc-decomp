#include "game/file_buffer.h"
#include "game/funcs.h"

extern "C" void File_FreeBuffer(FileBuffer *h, void *p)
{
    Heap_FreeOrFail(Heap_Get(h->heapId), p);
}
