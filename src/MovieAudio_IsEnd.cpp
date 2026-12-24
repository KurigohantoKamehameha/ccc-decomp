#include "game/movie_audio.h"

extern "C" int MovieSync_GetFlags(int, void *);

extern "C" int MovieAudio_IsEnd(MovieAudio *p0)
{
    int l0;
    MovieSync_GetFlags(p0->sync, (&l0));
    if ((l0 & 0x20) == 0) {
        return 0;
    }
    return 0x1;
}
