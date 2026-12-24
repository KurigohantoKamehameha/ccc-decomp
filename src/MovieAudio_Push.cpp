#include "game/movie_audio_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int sceKernelSignalSema(int, int);
int sceKernelWaitSema(int, int, int);

int MovieAudio_Push(unsigned int *arg0)
{
    sceKernelWaitSema((*(int *)((char *)arg0 + 0)), 1, 0);
    (*(int *)((char *)arg0 + 0x14)) = (int)((*(int *)((char *)arg0 + 0x14)) + 1);
    sceKernelSignalSema((*(int *)((char *)arg0 + 0)), 1);
    (*(int *)((char *)arg0 + 0xC)) =
        (int)((int)((*(int *)((char *)arg0 + 0xC)) + 1) % (int)(*(int *)((char *)arg0 + 0x18)));
    return 0;
}

#ifdef __cplusplus
}
#endif
