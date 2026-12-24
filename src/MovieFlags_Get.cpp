#include "game/movie_flags.h"
#include "game/movie_flags_funcs.h"

extern "C" {
int MovieFlags_Get(MovieFlags *movieFlags, int *out)
{
    int r = 0;
    MovieFlags_Lock(movieFlags);
    *out = movieFlags->flags;
    MovieFlags_Unlock(movieFlags);
    return r;
}
}
