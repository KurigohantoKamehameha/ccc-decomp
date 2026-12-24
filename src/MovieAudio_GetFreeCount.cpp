#include "game/movie_audio.h"

extern "C" int MovieAudio_GetFreeCount(MovieAudio *p0)
{
    return (p0->bufferCount - p0->filledCount);
}
