#include "game/movie_ring.h"
#include "game/movie_ring_funcs.h"

int MovieRing_SetState(MovieRing *movieRing, int p1)
{
    movieRing->state = p1;
    return 0;
}
