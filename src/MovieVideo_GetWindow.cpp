#include "game/movie_video.h"
#include "game/movie_video_funcs.h"

struct S2;
struct S3;

struct S2 {
    int value;
};

struct S3 {
    int value;
};

extern "C" int sceKernelWaitSema(int, int, int);
extern "C" int sceKernelSignalSema(int, int);

int MovieVideo_GetWindow(MovieVideo *movieVideo, int *p1, int *p2)
{
    sceKernelWaitSema(movieVideo->sema, 0x1, 0);
    ((S2 *)p1)->value = movieVideo->windowX;
    ((S3 *)p2)->value = movieVideo->windowY;
    sceKernelSignalSema(movieVideo->sema, 0x1);
    return 0;
}
