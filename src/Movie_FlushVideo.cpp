#include "game/movie_funcs.h"
#include "game/movie_ring_funcs.h"
#include "game/movie_sync_funcs.h"

struct PadState {
    unsigned char paused;
    int count;
};
#ifdef __cplusplus
extern "C" {
#endif
extern struct PadState g_MoviePlayback;
extern int g_MovieHasAudio, g_MovieAudioFirst, D_08A2A160;
int sceKernelDelayThreadCB(int);
int sceMpegAvcDecodeFlush(void *);
int sceMpegRingbufferAvailableSize(void *);
int sceKernelCheckCallback(void);

int Movie_FlushVideo(void *mpeg, void *ring, void *au, void *file, void *video, void *flag, unsigned char skip)
{
    int ret = 0;
    while (MovieRing_IsFull((MovieRing *)file) != 1) {
        ret = Movie_CheckEndFlag((int)flag);
        if (ret)
            goto fail;
        sceKernelDelayThreadCB(1000);
    }
    for (;;) {
        if (D_08A2A160 != 1) {
            D_08A2A160 = Movie_CheckBuffered((int *)video, (int)file, (int)flag);
        } else if (skip) {
            sceMpegAvcDecodeFlush(mpeg);
            Movie_RaiseAllFlags(flag);
            goto end;
        } else {
            Movie_ReadPad();
            if (g_MoviePlayback.paused && g_MoviePlayback.count >= 6) {
                sceMpegAvcDecodeFlush(mpeg);
                Movie_RaiseAllFlags(flag);
                goto end;
            }
        }
        if (MovieRing_IsReadEnd((MovieRing *)file) == 1 && sceMpegRingbufferAvailableSize(ring) == 0x3C0) {
            MovieSync_SetFlag((MovieSync *)flag, 0x20);
            for (;;) {
                ret = Movie_StopVideo((unsigned int)mpeg, (unsigned int *)video);
                if (ret < 0)
                    goto fail;
                if (ret == 0)
                    goto end;
                MovieSync_WaitVblank(flag);
            }
        }
        ret = Movie_CheckEndFlag((int)flag);
        if (ret)
            goto fail;
        if (g_MovieHasAudio == 1) {
            ret = Movie_DecodeAudio((unsigned int)mpeg, (int)au, (int)video, g_MovieAudioFirst);
            if (ret >= 0)
                g_MovieAudioFirst = 0;
            else if (ret != (int)0x80618001)
                goto fail;
        }
        ret = Movie_DecodeVideo(mpeg, au, (MovieTime *)video);
        if (ret != (int)0x80618001 && ret < 0)
            goto fail;
        MovieSync_WaitVblank(flag);
        sceKernelCheckCallback();
    }
fail:
    Movie_RaiseAllFlags(flag);
end:
    return ret;
}
#ifdef __cplusplus
}
#endif
