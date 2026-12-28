#include "game/file_buffer.h"
#include "game/file_buffer_funcs.h"
#include "game/file_buffer_globals.h"
#include "game/mem_funcs.h"
#include "game/heap_funcs.h"

FileBuffer *FileBuffer_Ctor(FileBuffer *fileBuffer)
{
    fileBuffer->vtable = FileBuffer_vtable;
    fileBuffer->data = 0;
    fileBuffer->f4 = 0;
    fileBuffer->flags = 0;
    fileBuffer->fC = 0;
    fileBuffer->fD = 0;
    fileBuffer->heapId = HEAP_GAME;
    fileBuffer->alignment = 0x10;
    return fileBuffer;
}

void FileBuffer_Dtor(FileBuffer *fileBuffer, int flag)
{
    if (fileBuffer) {
        fileBuffer->vtable = FileBuffer_vtable;
        fileBuffer->data = 0;
        fileBuffer->f4 = 0;
        if (flag & 1)
            Mem_Free(fileBuffer);
    }
}
