#include "game/int_ring.h"

extern "C" int IntRing_GetOffset(IntRing *s)
{
    return s->index;
}
