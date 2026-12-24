#include "game/movie_flags.h"

extern "C" {
void MovieFlags_Lock(struct MovieFlags *);
void MovieFlags_Unlock(struct MovieFlags *);

int MovieFlags_Get(MovieFlags *movieFlags, int *out)
{
    int r = 0;
    MovieFlags_Lock(movieFlags);
    *out = movieFlags->flags;
    MovieFlags_Unlock(movieFlags);
    return r;
}
}
