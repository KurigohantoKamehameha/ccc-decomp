#include "game/int_ring.h"
#include "game/int_ring_funcs.h"
#include "game/libc_funcs.h"

void IntRing_RotateForward(IntRing *intRing)
{
    if (!intRing->data) {
        return;
    }
    int first = intRing->data[0];
    for (unsigned int i = 0; i < ((unsigned int)intRing->size) - 1; i++) {
        int *p = &intRing->data[i];
        p[0] = p[1];
    }
    intRing->data[((unsigned int)intRing->size) - 1] = first;
    intRing->index++;
    if (intRing->index < 0) {
        int r = abs(intRing->index) % ((unsigned int)intRing->size);
        intRing->index = -r;
    } else {
        intRing->index = intRing->index % ((unsigned int)intRing->size);
    }
}
