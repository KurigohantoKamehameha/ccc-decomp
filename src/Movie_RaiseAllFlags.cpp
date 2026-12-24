#include "game/movie_funcs.h"
#include "game/movie_sync_funcs.h"

int Movie_RaiseAllFlags(void *arg0)
{
    MovieSync_RaiseAll((MovieSync *)arg0);
    return 0;
}
