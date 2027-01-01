#include "game/addr.h"
#include "game/movie_ring.h"
#include "game/movie_funcs.h"
#include "game/movie_ring_funcs.h"
#include "game/movie_sync_funcs.h"
#include "game/movie_sync.h"

int MovieRing_Setup(MovieRing *movieRing, Addr ring, Addr sync)
{
    movieRing->ring = (void *)ring;
    movieRing->sync = sync;
    return 0;
}

int MovieRing_SetFile(MovieRing *movieRing, int streamSize)
{
    movieRing->state = MOVIE_RING_READING;
    movieRing->streamSize = streamSize;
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
    MovieSync_GetFlags((MovieSync *)AS_POINTER(movieRing->sync), &flags);
    return ((flags & MOVIE_FLAG_READ_END) != 0);
}

int MovieRing_IsFull(MovieRing *movieRing)
{
    int flags;
    MovieSync_GetFlags((MovieSync *)AS_POINTER(movieRing->sync), &flags);
    int readEnd = MovieRing_IsReadEnd(movieRing);
    if (!(readEnd == 0)) {
        return 0x1;
    }
    int freeCount = Movie_RingFree(movieRing);
    return ((unsigned int)freeCount < 1);
}

int MovieRing_ReportBadRead(MovieRing *movieRing)
{
    MovieSync_SetFlag((MovieSync *)AS_POINTER(movieRing->sync), MOVIE_FLAG_READ_FAILED);
    return 0;
}

int MovieRing_SetReadEnd(MovieRing *movieRing)
{
    MovieSync_SetFlag((MovieSync *)AS_POINTER(movieRing->sync), MOVIE_FLAG_READ_END);
    return 0;
}

int MovieRing_UpdateState(MovieRing *movieRing)
{
    int flags;
    MovieSync_GetFlags((MovieSync *)AS_POINTER(movieRing->sync), &flags);
    if (!((flags & MOVIE_FLAG_STOP_ALL) != MOVIE_FLAG_STOP_ALL)) {
        MovieRing_SetState(movieRing, MOVIE_RING_DONE);
    }
    return 0;
}
