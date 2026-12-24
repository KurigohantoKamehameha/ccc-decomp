#include "game/file_buffer.h"
#include "game/funcs.h"
extern "C" char D_089BE770[];

extern "C" void *File_NewBuffer(FileBuffer *fileBuffer, unsigned int size)
{
    return Heap_NewOrFail(Heap_Get(fileBuffer->heapId), size, 3, fileBuffer->alignment, D_089BE770, 0x120);
}
