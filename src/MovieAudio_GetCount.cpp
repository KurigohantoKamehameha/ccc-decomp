#include "game/movie_audio.h"

extern "C" int MovieAudio_GetCount(MovieAudio *movieAudio)
{
    return movieAudio->filledCount;
}
