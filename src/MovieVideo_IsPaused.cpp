#include "game/movie_video.h"
#include "game/movie_video_funcs.h"

extern "C" {
struct Info {
    int size;
    char name[32];
    int attr;
    int init;
    int cur;
    int nwait;
};

int sceKernelReferEventFlagStatus(int, struct Info *);

int MovieVideo_IsPaused(MovieVideo *movieVideo)
{
    struct Info info;
    int r;
    info.size = sizeof(info);
    r = 0;
    sceKernelReferEventFlagStatus(movieVideo->event, &info);
    if (info.cur == 1)
        r = 1;
    return r;
}
}
