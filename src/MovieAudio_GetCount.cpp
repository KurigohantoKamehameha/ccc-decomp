#include "game/movie_audio.h"
#include "game/movie_audio_funcs.h"

int MovieAudio_GetCount(MovieAudio *movieAudio)
{
    return movieAudio->filledCount;
}
