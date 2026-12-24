#include "game/movie_ring.h"
#include "game/movie_ring_funcs.h"
#include "game/movie_sync_funcs.h"

int MovieRing_SetReadEnd(MovieRing *movieRing)
{
    MovieSync_SetFlag((MovieSync *)movieRing->sync, 0x10);
    return 0;
}
