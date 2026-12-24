#include "game/movie_video_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int sceKernelSignalSema(int, int, int);
int sceKernelWaitSema(int, int, int);

int MovieVideo_Push(void *arg0)
{
    int temp_hi;

    sceKernelWaitSema((*(int *)((char *)arg0 + 0)), 1, 0);
    temp_hi = (int)((*(int *)((char *)arg0 + 0x14)) + 1) % (int)(*(int *)((char *)arg0 + 0x20));
    (*(int *)((char *)arg0 + 0x1C)) = (int)((*(int *)((char *)arg0 + 0x1C)) + 1);
    (*(int *)((char *)arg0 + 0x14)) = temp_hi;
    sceKernelSignalSema((*(int *)((char *)arg0 + 0)), 1, temp_hi);
    return 0;
}

#ifdef __cplusplus
}
#endif
