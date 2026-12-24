#include "game/movie_audio.h"

struct S2;

struct S2 {
    int items[1];
};

extern "C" int MovieAudio_Output(MovieAudio *, int, S2 *);

extern "C" int MovieAudio_OutputCurrent(MovieAudio *p0)
{
    MovieAudio_Output(p0, ((S2 *)p0->buffers)->items[p0->readIndex], ((S2 *)p0->buffers));
    return 0;
}
