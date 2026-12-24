#include "game/movie_ring.h"

extern "C" int MovieRing_SetState(MovieRing *movieRing, int p1)
{
    movieRing->state = p1;
    return 0;
}
