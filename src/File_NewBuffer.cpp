#include "game/file_buffer.h"
#include "game/file_funcs.h"
#include "game/heap_funcs.h"
extern "C" char D_089BE770[];

void *File_NewBuffer(FileBuffer *fileBuffer, unsigned int size)
{
    return Heap_NewOrFail(Heap_Get(fileBuffer->heapId), size, 3, fileBuffer->alignment, D_089BE770, 0x120);
}
