#include "game/int_ring.h"

extern "C" int IntRing_GetSize(IntRing *intRing)
{
    return intRing->size;
}
