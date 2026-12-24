#include "game/movie_funcs.h"
#include "game/movie_sync_funcs.h"

int Movie_CheckReadDone(void *a)
{
    int st;
    MovieSync_GetFlags((MovieSync *)a, &st);
    if (st & 0x20)
        return 1;
    return -1;
}
