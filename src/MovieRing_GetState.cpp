#include "game/movie_ring.h"

extern "C" int MovieRing_GetState(MovieRing *s)
{
    return s->state;
}
