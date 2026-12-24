#include "game/movie_video.h"

struct S2;
struct S3;

struct S2 {
    int times[1];
};

struct S3 {
    int value;
};

extern "C" int MovieVideo_GetTime(MovieVideo *p0, S3 *p1)
{
    int ret;
    p1->value = ((S2 *)p0->times)->times[p0->readIndex];
    ret = 0x0;
    return ret;
}
