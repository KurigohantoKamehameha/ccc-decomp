#include "game/movie_sync.h"
#include "game/movie_flags_funcs.h"
#include "game/movie_sync_funcs.h"

void MovieSync_SetFlag(MovieSync *movieSync, int arg1)
{
    MovieFlags_Set(movieSync->buffer, arg1);
}
