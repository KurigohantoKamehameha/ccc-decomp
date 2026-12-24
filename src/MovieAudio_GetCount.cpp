#include "game/movie_audio.h"

extern "C" int MovieAudio_GetCount(MovieAudio *s)
{
    return s->filledCount;
}
