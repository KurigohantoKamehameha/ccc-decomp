#include "game/int_ring.h"

extern "C" int IntRing_GetOffset(IntRing *intRing)
{
    return intRing->index;
}
