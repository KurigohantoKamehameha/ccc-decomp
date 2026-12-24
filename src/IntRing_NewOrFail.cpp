#include "game/int_ring.h"
#include "game/int_ring_funcs.h"
#include "game/mem_funcs.h"

int IntRing_NewOrFail(IntRing *intRing, int p1)
{
    if (p1 == 0) {
        return 0;
    }
    if ((*(int *)&intRing->data) != 0) {
        return 0;
    }
    intRing->size = p1;
    int r0 = (int)Mem_NewArray((p1 << 2));
    (*(int *)&intRing->data) = r0;
    return (r0 != 0);
}
