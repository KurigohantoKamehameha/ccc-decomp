#include "game/movie_sync.h"

extern "C" void MovieFlags_Get(void *);

extern "C" void MovieSync_GetFlags(MovieSync *movieSync, int *arg1)
{
    MovieFlags_Get(movieSync->buffer);
}
