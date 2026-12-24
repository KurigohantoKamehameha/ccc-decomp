#include "game/movie_ring.h"
#include "game/movie_funcs.h"

extern "C" void sceMpegRingbufferAvailableSize(void *);

void Movie_RingFree(MovieRing *movieRing)
{
    sceMpegRingbufferAvailableSize(movieRing->ring);
}
