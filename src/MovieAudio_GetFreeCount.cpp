#include "game/movie_audio.h"

extern "C" int MovieAudio_GetFreeCount(MovieAudio *movieAudio)
{
    return (movieAudio->bufferCount - movieAudio->filledCount);
}
