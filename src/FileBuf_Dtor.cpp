#include "game/funcs.h"
extern "C" int FileBuf_Release(int);

extern "C" void FileBuf_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    FileBuf_Release(p0);
    if ((p1 & 1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
}
