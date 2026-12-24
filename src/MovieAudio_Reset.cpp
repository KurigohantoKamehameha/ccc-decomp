#include "game/movie_audio.h"

extern "C" int g_MovieAudioPlayed;
extern "C" int g_MovieAudioMissed;

extern "C" int MovieAudio_Reset(MovieAudio *p0)
{
    g_MovieAudioPlayed = 0;
    g_MovieAudioMissed = 0;
    p0->writeIndex = 0;
    p0->readIndex = 0;
    p0->filledCount = 0;
    return 0;
}
