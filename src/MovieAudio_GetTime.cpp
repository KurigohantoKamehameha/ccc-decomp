#include "game/movie_audio.h"
#include "game/movie_audio_funcs.h"

struct S2;
struct S3;

struct S2 {
    int times[1];
};

struct S3 {
    int value;
};

int MovieAudio_GetTime(MovieAudio *movieAudio, int *p1Arg)
{
    S3 *p1 = (S3 *)p1Arg;
    int ret;
    p1->value = ((S2 *)movieAudio->times)->times[movieAudio->readIndex];
    ret = 0x0;
    return ret;
}
