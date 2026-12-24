#include "game/movie_flags.h"
#include "game/movie_flags_funcs.h"

int MovieFlags_Clear(MovieFlags *movieFlags)
{
    int ret = 0x0;
    MovieFlags_Lock(movieFlags);
    movieFlags->flags = 0;
    MovieFlags_Unlock(movieFlags);
    return ret;
}
