#include "game/heap_funcs.h"
#include "game/motion_funcs.h"

void Motion_Dtor(void *motion, int flag)
{
    if (motion) {
        Motion_Release((Motion *)motion);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), motion);
    }
}
