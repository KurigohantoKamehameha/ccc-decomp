#include "game/movie_ring.h"

extern "C" int MovieSync_GetFlags(int, void *);
extern "C" int MovieRing_IsReadEnd(MovieRing *);
extern "C" int Movie_RingFree(MovieRing *);

extern "C" int MovieRing_IsFull(MovieRing *movieRing)
{
    int l0;
    MovieSync_GetFlags(movieRing->sync, (&l0));
    int r1 = MovieRing_IsReadEnd(movieRing);
    if (!(r1 == 0)) {
        return 0x1;
    }
    int r2 = Movie_RingFree(movieRing);
    return ((unsigned int)r2 < 1);
}
