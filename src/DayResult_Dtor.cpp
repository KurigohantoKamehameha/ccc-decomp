#include "game/day_result.h"
#include "game/day_result_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
extern "C" char DayResult_vtable[1];

void DayResult_Dtor(DayResult *dayResult, int f)
{
    if (dayResult) {
        dayResult->vtable = (void *)DayResult_vtable;
        FileBuf_Release((FileBuffer *)((char *)dayResult + 0xB8));
        FileBuf_Dtor((int)((char *)dayResult + 0xB8), 2);
        Surface_Dtor((Surface *)((char *)dayResult + 0x50), 2);
        Task_Dtor((Task *)dayResult, 0);
        if (f & 1)
            Mem_Free(dayResult);
    }
}
