#include "game/movie_ring.h"
#include "game/movie_ring_funcs.h"

int MovieRing_SetFile(MovieRing *movieRing, int p1)
{
    movieRing->state = 0x1;
    movieRing->packetCount = p1;
    return 0;
}
