#include "game/file_buffer.h"
#include "game/funcs.h"
extern "C" char FileBuffer_vtable[];

extern "C" void FileBuffer_Dtor(FileBuffer *fileBuffer, int flag)
{
    if (fileBuffer) {
        fileBuffer->vtable = FileBuffer_vtable;
        fileBuffer->data = 0;
        fileBuffer->f4 = 0;
        if (flag & 1)
            Mem_Free(fileBuffer);
    }
}
