#include "game/int_ring.h"
#include "game/int_ring_funcs.h"
#include "game/mem_funcs.h"
extern "C" char IntRing_vtable[1];

void IntRing_Dtor(IntRing *intRing, int f)
{
    if (intRing) {
        intRing->vtable = (int)((void *)IntRing_vtable);
        IntRing_Clear(intRing);
        if (f & 1)
            Mem_Free(intRing);
    }
}
