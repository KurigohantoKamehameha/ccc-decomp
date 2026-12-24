#include "game/file_buffer.h"
#include "game/file_buffer_funcs.h"
#include "game/file_buffer_globals.h"

FileBuffer *FileBuffer_Ctor(FileBuffer *fileBuffer)
{
    fileBuffer->vtable = FileBuffer_vtable;
    fileBuffer->data = 0;
    fileBuffer->f4 = 0;
    fileBuffer->flags = 0;
    fileBuffer->fC = 0;
    fileBuffer->fD = 0;
    fileBuffer->heapId = 3;
    fileBuffer->alignment = 0x10;
    return fileBuffer;
}
