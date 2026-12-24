#include "game/movie_ring.h"

extern "C" int MovieSync_GetFlags(int, void *);

extern "C" int MovieRing_IsReadEnd(MovieRing *p0)
{
    int l0;
    MovieSync_GetFlags(p0->sync, (&l0));
    return ((l0 & 0x10) != 0);
}
