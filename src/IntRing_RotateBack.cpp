#include "game/int_ring.h"
#include "game/int_ring_funcs.h"
#include "game/libc_funcs.h"

void IntRing_RotateBack(IntRing *intRing)
{
    if (!intRing->data) {
        return;
    }
    int n = ((unsigned int)intRing->size) - 1;
    int last = intRing->data[n];
    for (int i = n; i > 0; i--) {
        intRing->data[i] = intRing->data[i - 1];
    }
    intRing->data[0] = last;
    intRing->index--;
    if (intRing->index < 0) {
        int r = abs(intRing->index) % ((unsigned int)intRing->size);
        intRing->index = -r;
    } else {
        intRing->index = intRing->index % ((unsigned int)intRing->size);
    }
}
