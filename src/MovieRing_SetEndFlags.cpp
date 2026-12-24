#include "game/movie_ring.h"
#include "game/movie_ring_funcs.h"
#include "game/movie_sync_funcs.h"

int MovieRing_SetEndFlags(MovieRing *movieRing)
{
    MovieSync_SetFlag((MovieSync *)movieRing->sync, 0xC00);
    return 0;
}
