#include "game/movie_ring.h"
#include "game/movie_ring_funcs.h"
#include "game/movie_sync_funcs.h"

int MovieRing_UpdateState(MovieRing *movieRing)
{
    int l0;
    MovieSync_GetFlags((MovieSync *)movieRing->sync, (&l0));
    if (!((l0 & 0xFF) != 0xFF)) {
        MovieRing_SetState(movieRing, 0x3);
    }
    return 0;
}
