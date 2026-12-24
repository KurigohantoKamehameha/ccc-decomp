#include "game/funcs.h"
#include "game/int_ring.h"
extern "C" char IntRing_vtable[1];
extern "C" void IntRing_Clear(void *);

extern "C" void IntRing_Dtor(IntRing *intRing, int f)
{
    if (intRing) {
        intRing->vtable = (int)((void *)IntRing_vtable);
        IntRing_Clear(intRing);
        if (f & 1)
            Mem_Free(intRing);
    }
}
