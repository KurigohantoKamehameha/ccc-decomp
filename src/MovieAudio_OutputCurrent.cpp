#include "game/movie_audio.h"

struct S2;

struct S2 {
    int items[1];
};

extern "C" int MovieAudio_Output(MovieAudio *, int, S2 *);

extern "C" int MovieAudio_OutputCurrent(MovieAudio *movieAudio)
{
    MovieAudio_Output(movieAudio, ((S2 *)movieAudio->buffers)->items[movieAudio->readIndex], ((S2 *)movieAudio->buffers));
    return 0;
}
