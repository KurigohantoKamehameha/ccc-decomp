extern "C" {
typedef unsigned int undefined4;
extern int g_MovieDecodeTarget;
int MovieTime_Pop(...);
int MovieVideo_GetWriteBuffer(...);
int MovieVideo_Push(...);
int MovieVideo_GetFreeCount(...);
int MovieVideo_SetTime(...);
int sceMpegAvcDecodeStopYCbCr(...);

int Movie_StopVideo(undefined4 param_1, undefined4 *param_2)
{
    int iVar1;
    undefined4 local_20;
    undefined4 local_1c;
    volatile int local_18;
    iVar1 = MovieVideo_GetFreeCount(*param_2);
    if (!iVar1) {
        iVar1 = 1;
    } else {
        MovieVideo_GetWriteBuffer(*param_2, &local_20);
        g_MovieDecodeTarget = local_20;
        iVar1 = sceMpegAvcDecodeStopYCbCr(param_1, &g_MovieDecodeTarget, &local_18);
        if ((iVar1 == 0) && ((iVar1 = 0, local_18 > 0))) {
            MovieTime_Pop(param_2, &local_1c);
            MovieVideo_SetTime(*param_2, local_1c);
            MovieVideo_Push(*param_2);
            iVar1 = 0;
        }
    }
    return iVar1;
}
}
