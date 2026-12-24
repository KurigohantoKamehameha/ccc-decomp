#include "game/movie_audio.h"
#include "game/movie_audio_funcs.h"

extern "C" int g_MovieAudioPlayed;
extern "C" int g_MovieAudioMissed;

int MovieAudio_Reset(MovieAudio *movieAudio)
{
    g_MovieAudioPlayed = 0;
    g_MovieAudioMissed = 0;
    movieAudio->writeIndex = 0;
    movieAudio->readIndex = 0;
    movieAudio->filledCount = 0;
    return 0;
}
