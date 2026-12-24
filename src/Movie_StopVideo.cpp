#include "game/movie_funcs.h"
#include "game/movie_time_funcs.h"
#include "game/movie_video_funcs.h"

extern "C" {
extern int g_MovieDecodeTarget;
int sceMpegAvcDecodeStopYCbCr(...);

int Movie_StopVideo(unsigned int param_1, unsigned int *param_2)
{
    int iVar1;
    unsigned int local_20;
    unsigned int local_1c;
    volatile int local_18;
    iVar1 = MovieVideo_GetFreeCount((MovieVideo *)*param_2);
    if (!iVar1) {
        iVar1 = 1;
    } else {
        MovieVideo_GetWriteBuffer((void *)*param_2, &local_20);
        g_MovieDecodeTarget = local_20;
        iVar1 = sceMpegAvcDecodeStopYCbCr(param_1, &g_MovieDecodeTarget, &local_18);
        if ((iVar1 == 0) && ((iVar1 = 0, local_18 > 0))) {
            MovieTime_Pop((MovieTime *)param_2, &local_1c);
            MovieVideo_SetTime((MovieVideo *)*param_2, local_1c);
            MovieVideo_Push((void *)*param_2);
            iVar1 = 0;
        }
    }
    return iVar1;
}
}
