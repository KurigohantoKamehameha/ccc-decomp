#include "game/funcs.h"
#include "game/day_result.h"
extern "C" char DayResult_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void FileBuf_Release(void *);
extern "C" void Surface_Dtor(void *, int);

extern "C" void DayResult_Dtor(struct DayResult *t, int f)
{
    if (t) {
        t->vtable = (void *)DayResult_vtable;
        FileBuf_Release(((char *)t + 0xB8));
        FileBuf_Dtor(((char *)t + 0xB8), 2);
        Surface_Dtor(((char *)t + 0x50), 2);
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
