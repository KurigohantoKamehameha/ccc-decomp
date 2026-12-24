#include "game/movie_sync.h"

extern "C" void MovieFlags_Set(void *);

extern "C" void MovieSync_SetFlag(MovieSync *s)
{
    MovieFlags_Set(s->buffer);
}
