#include "game/movie_video.h"

struct S2;

struct S2 {
    int times[1];
};

extern "C" int MovieVideo_SetTime(MovieVideo *movieVideo, int p1)
{
    int ret = 0x0;
    ((S2 *)movieVideo->times)->times[movieVideo->writeIndex] = p1;
    return ret;
}
