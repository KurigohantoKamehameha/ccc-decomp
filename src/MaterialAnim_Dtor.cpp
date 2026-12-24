#include "game/funcs.h"
extern "C" void MaterialAnim_Release(void *);

extern "C" void MaterialAnim_Dtor(void *r, int flag)
{
    if (r) {
        MaterialAnim_Release(r);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), r);
    }
}
