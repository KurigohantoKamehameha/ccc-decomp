#include "game/movie_audio.h"
#include "game/movie_audio_funcs.h"

struct S2;

struct S2 {
    int items[1];
};

int MovieAudio_OutputCurrent(MovieAudio *movieAudio)
{
    MovieAudio_Output(movieAudio, (void *)(((S2 *)movieAudio->buffers)->items[movieAudio->readIndex]), ((S2 *)movieAudio->buffers));
    return 0;
}
