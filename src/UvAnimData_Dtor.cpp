#include "game/uv_anim_data.h"
#include "game/funcs.h"
#include "game/anim_timing.h"
extern "C" char FileBuffer_vtable[];
extern "C" void UvAnimData_Release(UvAnimData *);
extern "C" void FileBuffer_Dtor(UvAnimData *, int);

extern "C" void UvAnimData_Dtor(UvAnimData *c, int flag)
{
    if (c) {
        c->vtable = FileBuffer_vtable;
        UvAnimData_Release(c);
        FileBuffer_Dtor(c, 0);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), c);
    }
}
