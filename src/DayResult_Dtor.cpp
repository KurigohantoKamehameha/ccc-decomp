#include "game/funcs.h"
#include "game/day_result.h"
extern "C" char DayResult_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void FileBuf_Release(void *);
extern "C" void Surface_Dtor(void *, int);

extern "C" void DayResult_Dtor(DayResult *dayResult, int f)
{
    if (dayResult) {
        dayResult->vtable = (void *)DayResult_vtable;
        FileBuf_Release(((char *)dayResult + 0xB8));
        FileBuf_Dtor(((char *)dayResult + 0xB8), 2);
        Surface_Dtor(((char *)dayResult + 0x50), 2);
        Task_Dtor(dayResult, 0);
        if (f & 1)
            Mem_Free(dayResult);
    }
}
