#include "game/movie_ring.h"

extern "C" int MovieSync_SetFlag(int, int);

extern "C" int MovieRing_SetEndFlags(MovieRing *p0)
{
    MovieSync_SetFlag(p0->sync, 0xC00);
    return 0;
}
