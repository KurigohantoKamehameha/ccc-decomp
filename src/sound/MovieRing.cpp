#include "game/movie_ring.h"
#include "game/movie_ring_funcs.h"
#include "game/movie_sync_funcs.h"

extern "C" {
extern int Movie_RingFree(MovieRing *);
}

int MovieRing_Setup(MovieRing *movieRing, int ring, int sync)
{
    movieRing->ring = (void *)ring;
    movieRing->sync = sync;
    return 0;
}

int MovieRing_SetFile(MovieRing *movieRing, int packetCount)
{
    movieRing->state = 0x1;
    movieRing->packetCount = packetCount;
    return 0;
}

int MovieRing_Release(void *movieRing)
{
    return 0;
}

int MovieRing_GetState(MovieRing *movieRing)
{
    return movieRing->state;
}

int MovieRing_SetState(MovieRing *movieRing, int state)
{
    movieRing->state = state;
    return 0;
}

int MovieRing_IsReadEnd(MovieRing *movieRing)
{
    int flags;
    MovieSync_GetFlags((MovieSync *)movieRing->sync, &flags);
    return ((flags & 0x10) != 0);
}

int MovieRing_IsFull(MovieRing *movieRing)
{
    int flags;
    MovieSync_GetFlags((MovieSync *)movieRing->sync, &flags);
    int readEnd = MovieRing_IsReadEnd(movieRing);
    if (!(readEnd == 0)) {
        return 0x1;
    }
    int freeCount = Movie_RingFree(movieRing);
    return ((unsigned int)freeCount < 1);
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
    int flags;
    MovieSync_GetFlags((MovieSync *)movieRing->sync, &flags);
    if (!((flags & 0xFF) != 0xFF)) {
        MovieRing_SetState(movieRing, 0x3);
    }
    return 0;
}
