#include "game/movie_ring.h"

extern "C" int MovieRing_SetFile(MovieRing *p0, int p1)
{
    p0->state = 0x1;
    p0->packetCount = p1;
    return 0;
}
