#include "game/movie_audio.h"
#include "game/movie_audio_funcs.h"
#include "game/movie_sync_funcs.h"

int MovieAudio_IsEnd(MovieAudio *movieAudio)
{
    int l0;
    MovieSync_GetFlags((MovieSync *)movieAudio->sync, (&l0));
    if ((l0 & 0x20) == 0) {
        return 0;
    }
    return 0x1;
}
