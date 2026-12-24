#include "game/movie_audio.h"
#include "game/movie_audio_funcs.h"

int MovieAudio_GetFreeCount(MovieAudio *movieAudio)
{
    return (movieAudio->bufferCount - movieAudio->filledCount);
}
