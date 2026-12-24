#include "game/int_ring.h"

extern "C" int Mem_NewArray(int, int);

extern "C" int IntRing_NewOrFail(IntRing *p0, int p1)
{
    if (p1 == 0) {
        return 0;
    }
    if ((*(int *)&p0->data) != 0) {
        return 0;
    }
    p0->size = p1;
    int r0 = Mem_NewArray((p1 << 2), (*(int *)&p0->data));
    (*(int *)&p0->data) = r0;
    return (r0 != 0);
}
