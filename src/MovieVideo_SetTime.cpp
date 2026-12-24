#include "game/movie_video.h"

struct S2;

struct S2 {
    int times[1];
};

extern "C" int MovieVideo_SetTime(MovieVideo *p0, int p1)
{
    int ret = 0x0;
    ((S2 *)p0->times)->times[p0->writeIndex] = p1;
    return ret;
}
