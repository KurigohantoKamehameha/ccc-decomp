#include "game/movie_flags.h"

extern "C" {
void MovieFlags_Lock(struct MovieFlags *);
void MovieFlags_Unlock(struct MovieFlags *);

int MovieFlags_Get(struct MovieFlags *o, int *out)
{
    int r = 0;
    MovieFlags_Lock(o);
    *out = o->flags;
    MovieFlags_Unlock(o);
    return r;
}
}
