#include "game/movie_sync.h"
#include "game/movie_flags_funcs.h"
#include "game/movie_sync_funcs.h"

void MovieSync_GetFlags(MovieSync *movieSync, int *arg1)
{
    MovieFlags_Get((MovieFlags *)movieSync->buffer, arg1);
}
