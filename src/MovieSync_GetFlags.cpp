#include "game/movie_sync.h"

extern "C" void MovieFlags_Get(void *);

extern "C" void MovieSync_GetFlags(MovieSync *s)
{
    MovieFlags_Get(s->buffer);
}
