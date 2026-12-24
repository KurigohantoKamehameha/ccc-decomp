#include "game/movie_ring.h"

extern "C" void sceMpegRingbufferAvailableSize(void *);

extern "C" void Movie_RingFree(MovieRing *movieRing)
{
    sceMpegRingbufferAvailableSize(movieRing->ring);
}
