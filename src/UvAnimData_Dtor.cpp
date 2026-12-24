#include "game/uv_anim_data.h"
#include "game/anim_timing.h"
#include "game/file_buffer_funcs.h"
#include "game/heap_funcs.h"
#include "game/uv_anim_data_funcs.h"
#include "game/file_buffer_globals.h"

void UvAnimData_Dtor(UvAnimData *uvAnimData, int flag)
{
    if (uvAnimData) {
        uvAnimData->vtable = FileBuffer_vtable;
        UvAnimData_Release(uvAnimData);
        FileBuffer_Dtor((FileBuffer *)uvAnimData, 0);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), uvAnimData);
    }
}
