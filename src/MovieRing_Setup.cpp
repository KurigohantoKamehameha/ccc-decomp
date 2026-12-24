#include "game/movie_ring.h"

extern "C" int MovieRing_Setup(MovieRing *p0, int p1, int p2)
{
    p0->ring = (void *)(p1);
    p0->sync = p2;
    return 0;
}
