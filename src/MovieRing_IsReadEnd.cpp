#include "game/movie_ring.h"
#include "game/movie_ring_funcs.h"
#include "game/movie_sync_funcs.h"

int MovieRing_IsReadEnd(MovieRing *movieRing)
{
    int l0;
    MovieSync_GetFlags((MovieSync *)movieRing->sync, (&l0));
    return ((l0 & 0x10) != 0);
}
