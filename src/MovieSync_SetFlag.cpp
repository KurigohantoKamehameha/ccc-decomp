#include "game/movie_sync.h"

extern "C" void MovieFlags_Set(void *);

extern "C" void MovieSync_SetFlag(MovieSync *movieSync, int arg1)
{
    MovieFlags_Set(movieSync->buffer);
}
