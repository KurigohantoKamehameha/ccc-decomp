#include "game/funcs.h"
#include "game/int_ring.h"
extern "C" char IntRing_vtable[1];
extern "C" void IntRing_Clear(void *);

extern "C" void IntRing_Dtor(struct IntRing *t, int f)
{
    if (t) {
        t->vtable = (int)((void *)IntRing_vtable);
        IntRing_Clear(t);
        if (f & 1)
            Mem_Free(t);
    }
}
