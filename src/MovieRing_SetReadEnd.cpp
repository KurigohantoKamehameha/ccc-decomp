#include "game/movie_ring.h"

extern "C" int MovieSync_SetFlag(int, int);

extern "C" int MovieRing_SetReadEnd(MovieRing *movieRing)
{
    MovieSync_SetFlag(movieRing->sync, 0x10);
    return 0;
}
