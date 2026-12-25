#include "game/heap_funcs.h"
#include "game/motion_funcs.h"

void Motion_Dtor(void *r, int flag)
{
    if (r) {
        Motion_Release((Motion *)r);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), r);
    }
}
