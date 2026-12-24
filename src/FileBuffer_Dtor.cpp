#include "game/file_buffer.h"
#include "game/file_buffer_funcs.h"
#include "game/mem_funcs.h"
#include "game/file_buffer_globals.h"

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
