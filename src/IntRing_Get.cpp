#include "game/int_ring.h"

extern "C" int IntRing_Get(IntRing *intRing, int *out, unsigned int i)
{
    if (intRing->data && i < intRing->size) {
        *out = intRing->data[i];
        return 1;
    }
    return 0;
}
