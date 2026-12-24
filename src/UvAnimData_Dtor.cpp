#include "game/uv_anim_data.h"
#include "game/funcs.h"
#include "game/anim_timing.h"
extern "C" char FileBuffer_vtable[];
extern "C" void UvAnimData_Release(UvAnimData *);
extern "C" void FileBuffer_Dtor(UvAnimData *, int);

extern "C" void UvAnimData_Dtor(UvAnimData *uvAnimData, int flag)
{
    if (uvAnimData) {
        uvAnimData->vtable = FileBuffer_vtable;
        UvAnimData_Release(uvAnimData);
        FileBuffer_Dtor(uvAnimData, 0);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), uvAnimData);
    }
}
