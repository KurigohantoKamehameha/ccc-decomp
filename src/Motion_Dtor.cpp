#include "game/funcs.h"
extern "C" void Motion_Release(void *);

extern "C" void Motion_Dtor(void *r, int flag)
{
    if (r) {
        Motion_Release(r);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), r);
    }
}
