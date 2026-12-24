#include "game/int_ring.h"

extern "C" int IntRing_Get(struct IntRing *v, int *out, unsigned i)
{
    if (v->data && i < v->size) {
        *out = v->data[i];
        return 1;
    }
    return 0;
}
