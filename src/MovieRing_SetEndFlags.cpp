#include "game/movie_ring.h"

extern "C" int MovieSync_SetFlag(int, int);

extern "C" int MovieRing_SetEndFlags(MovieRing *movieRing)
{
    MovieSync_SetFlag(movieRing->sync, 0xC00);
    return 0;
}
