#include "game/movie_ring.h"
#include "game/movie_ring_funcs.h"

int MovieRing_Setup(MovieRing *movieRing, int p1, int p2)
{
    movieRing->ring = (void *)(p1);
    movieRing->sync = p2;
    return 0;
}
