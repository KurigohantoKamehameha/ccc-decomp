#include "game/movie_video.h"
#include "game/movie_video_funcs.h"

struct S2;
struct S3;

struct S2 {
    int times[1];
};

struct S3 {
    int value;
};

int MovieVideo_GetTime(MovieVideo *movieVideo, int *p1Arg)
{
    S3 *p1 = (S3 *)p1Arg;
    int ret;
    p1->value = ((S2 *)movieVideo->times)->times[movieVideo->readIndex];
    ret = 0x0;
    return ret;
}
