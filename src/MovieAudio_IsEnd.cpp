#include "game/movie_audio.h"

extern "C" int MovieSync_GetFlags(int, void *);

extern "C" int MovieAudio_IsEnd(MovieAudio *movieAudio)
{
    int l0;
    MovieSync_GetFlags(movieAudio->sync, (&l0));
    if ((l0 & 0x20) == 0) {
        return 0;
    }
    return 0x1;
}
