#include "game/movie_ring.h"

extern "C" int MovieSync_GetFlags(int, void *);
extern "C" int MovieRing_SetState(MovieRing *, int);

extern "C" int MovieRing_UpdateState(MovieRing *p0)
{
    int l0;
    MovieSync_GetFlags(p0->sync, (&l0));
    if (!((l0 & 0xFF) != 0xFF)) {
        MovieRing_SetState(p0, 0x3);
    }
    return 0;
}
