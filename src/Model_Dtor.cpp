#include "game/funcs.h"
extern "C" void Model_Unload(void *);

extern "C" void Model_Dtor(void *r, int flag)
{
    if (r) {
        Model_Unload(r);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), r);
    }
}
