struct PadState {
    unsigned char paused;
    int count;
};
#ifdef __cplusplus
extern "C" {
#endif
extern struct PadState g_MoviePlayback;
extern int g_MovieHasAudio, g_MovieAudioFirst, D_08A2A160;
int MovieRing_IsFull(void *);
int Movie_CheckEndFlag(void *);
int sceKernelDelayThreadCB(int);
int Movie_CheckBuffered(void *, void *, void *);
int sceMpegAvcDecodeFlush(void *);
int Movie_RaiseAllFlags(void *);
void Movie_ReadPad(void);
int MovieRing_IsReadEnd(void *);
int sceMpegRingbufferAvailableSize(void *);
int MovieSync_SetFlag(void *, int);
int Movie_StopVideo(void *, void *);
int MovieSync_WaitVblank(void *);
int Movie_DecodeAudio(void *, void *, void *, int);
int Movie_DecodeVideo(void *, void *, void *);
int sceKernelCheckCallback(void);

int Movie_FlushVideo(void *mpeg, void *ring, void *au, void *file, void *video, void *flag, unsigned char skip)
{
    int ret = 0;
    while (MovieRing_IsFull(file) != 1) {
        ret = Movie_CheckEndFlag(flag);
        if (ret)
            goto fail;
        sceKernelDelayThreadCB(1000);
    }
    for (;;) {
        if (D_08A2A160 != 1) {
            D_08A2A160 = Movie_CheckBuffered(video, file, flag);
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
        if (MovieRing_IsReadEnd(file) == 1 && sceMpegRingbufferAvailableSize(ring) == 0x3C0) {
            MovieSync_SetFlag(flag, 0x20);
            for (;;) {
                ret = Movie_StopVideo(mpeg, video);
                if (ret < 0)
                    goto fail;
                if (ret == 0)
                    goto end;
                MovieSync_WaitVblank(flag);
            }
        }
        ret = Movie_CheckEndFlag(flag);
        if (ret)
            goto fail;
        if (g_MovieHasAudio == 1) {
            ret = Movie_DecodeAudio(mpeg, au, video, g_MovieAudioFirst);
            if (ret >= 0)
                g_MovieAudioFirst = 0;
            else if (ret != (int)0x80618001)
                goto fail;
        }
        ret = Movie_DecodeVideo(mpeg, au, video);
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
