#include "game/file_buf_funcs.h"
#include "game/mem_funcs.h"

void FileBuf_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    FileBuf_Release((FileBuffer *)p0);
    if ((p1 & 1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
}
