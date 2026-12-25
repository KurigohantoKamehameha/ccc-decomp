#include "game/movie_ring.h"
#include "game/movie_ring_funcs.h"
#include "game/movie_sync_funcs.h"

extern "C" {
extern int Movie_RingFree(MovieRing *);
}

int MovieRing_Setup(MovieRing *movieRing, int p1, int p2)
{
    movieRing->ring = (void *)(p1);
    movieRing->sync = p2;
    return 0;
}

int MovieRing_SetFile(MovieRing *movieRing, int p1)
{
    movieRing->state = 0x1;
    movieRing->packetCount = p1;
    return 0;
}

int MovieRing_Release(void *arg0)
{
    return 0;
}

int MovieRing_GetState(MovieRing *movieRing)
{
    return movieRing->state;
}

int MovieRing_SetState(MovieRing *movieRing, int p1)
{
    movieRing->state = p1;
    return 0;
}

int MovieRing_IsReadEnd(MovieRing *movieRing)
{
    int l0;
    MovieSync_GetFlags((MovieSync *)movieRing->sync, (&l0));
    return ((l0 & 0x10) != 0);
}

int MovieRing_IsFull(MovieRing *movieRing)
{
    int l0;
    MovieSync_GetFlags((MovieSync *)movieRing->sync, (&l0));
    int r1 = MovieRing_IsReadEnd(movieRing);
    if (!(r1 == 0)) {
        return 0x1;
    }
    int r2 = Movie_RingFree(movieRing);
    return ((unsigned int)r2 < 1);
}

int MovieRing_SetEndFlags(MovieRing *movieRing)
{
    MovieSync_SetFlag((MovieSync *)movieRing->sync, 0xC00);
    return 0;
}

int MovieRing_SetReadEnd(MovieRing *movieRing)
{
    MovieSync_SetFlag((MovieSync *)movieRing->sync, 0x10);
    return 0;
}

int MovieRing_UpdateState(MovieRing *movieRing)
{
    int l0;
    MovieSync_GetFlags((MovieSync *)movieRing->sync, (&l0));
    if (!((l0 & 0xFF) != 0xFF)) {
        MovieRing_SetState(movieRing, 0x3);
    }
    return 0;
}
