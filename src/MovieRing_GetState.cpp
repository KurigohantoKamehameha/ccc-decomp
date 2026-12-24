#include "game/movie_ring.h"

extern "C" int MovieRing_GetState(MovieRing *movieRing)
{
    return movieRing->state;
}
