#include "game/movie_ring.h"

extern "C" int MovieRing_SetState(MovieRing *p0, int p1)
{
    p0->state = p1;
    return 0;
}
