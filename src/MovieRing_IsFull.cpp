#include "game/movie_ring.h"
#include "game/movie_ring_funcs.h"
#include "game/movie_sync_funcs.h"

extern "C" int Movie_RingFree(MovieRing *);

int MovieRing_IsFull(MovieRing *movieRing)
{
    int l0;
    MovieSync_GetFlags((MovieSync *)movieRing->sync, (&l0));
    int r1 = MovieRing_IsReadEnd(movieRing);
    if (!(r1 == 0)) {
        return 0x1;
    }
    int r2 = Movie_RingFree(movieRing);
    return ((unsigned int)r2 < 1);
}
