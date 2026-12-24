#include "game/movie_ring.h"

extern "C" int MovieSync_GetFlags(int, void *);
extern "C" int MovieRing_SetState(MovieRing *, int);

extern "C" int MovieRing_UpdateState(MovieRing *movieRing)
{
    int l0;
    MovieSync_GetFlags(movieRing->sync, (&l0));
    if (!((l0 & 0xFF) != 0xFF)) {
        MovieRing_SetState(movieRing, 0x3);
    }
    return 0;
}
