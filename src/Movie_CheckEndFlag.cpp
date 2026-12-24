#include "game/movie_funcs.h"
#include "game/movie_sync_funcs.h"

int Movie_CheckEndFlag(int p0)
{
    int l0;
    MovieSync_GetFlags((MovieSync *)p0, (&l0));
    if ((l0 & 0x800) == 0) {
        return 0;
    }
    return -1;
}
