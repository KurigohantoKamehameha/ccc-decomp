#include "game/file_buffer.h"
#include "game/funcs.h"
extern "C" char FileBuffer_vtable[];

extern "C" void FileBuffer_Dtor(FileBuffer *h, int flag)
{
    if (h) {
        h->vtable = FileBuffer_vtable;
        h->data = 0;
        h->f4 = 0;
        if (flag & 1)
            Mem_Free(h);
    }
}
