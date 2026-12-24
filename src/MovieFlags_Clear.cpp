#include "game/movie_flags.h"

extern "C" int MovieFlags_Lock();
extern "C" int MovieFlags_Unlock(MovieFlags *);

extern "C" int MovieFlags_Clear(MovieFlags *movieFlags)
{
    int ret = 0x0;
    MovieFlags_Lock();
    movieFlags->flags = 0;
    MovieFlags_Unlock(movieFlags);
    return ret;
}
