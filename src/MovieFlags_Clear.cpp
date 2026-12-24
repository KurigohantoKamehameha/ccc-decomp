#include "game/movie_flags.h"

extern "C" int MovieFlags_Lock();
extern "C" int MovieFlags_Unlock(MovieFlags *);

extern "C" int MovieFlags_Clear(MovieFlags *p0)
{
    int ret = 0x0;
    MovieFlags_Lock();
    p0->flags = 0;
    MovieFlags_Unlock(p0);
    return ret;
}
