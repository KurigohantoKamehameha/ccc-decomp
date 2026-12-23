struct PadState { unsigned char paused; int count; };
#ifdef __cplusplus
extern "C" {
#endif
extern struct PadState D_08B6C740;
extern int D_08A2A118, D_08A2A15C, D_08A2A160;
int func_08918054(void *);
int func_08915E28(void *);
int sceKernelDelayThreadCB(int);
int func_08915CF4(void *, void *, void *);
int sceMpegAvcDecodeFlush(void *);
int func_08915E68(void *);
void Movie_ReadPad(void);
int func_08918028(void *);
int sceMpegRingbufferAvailableSize(void *);
int func_08916E30(void *, int);
int Movie_StopVideo(void *, void *);
int func_08916F8C(void *);
int Movie_DecodeAudio(void *, void *, void *, int);
int Movie_DecodeVideo(void *, void *, void *);
int sceKernelCheckCallback(void);
int Movie_FlushVideo(void *mpeg, void *ring, void *au, void *file, void *video, void *flag, unsigned char skip) {
    int ret = 0;
    while (func_08918054(file) != 1) {
        ret = func_08915E28(flag);
        if (ret) goto fail;
        sceKernelDelayThreadCB(1000);
    }
    for (;;) {
        if (D_08A2A160 != 1) {
            D_08A2A160 = func_08915CF4(video, file, flag);
        } else if (skip) {
            sceMpegAvcDecodeFlush(mpeg);
            func_08915E68(flag);
            goto end;
        } else {
            Movie_ReadPad();
            if (D_08B6C740.paused && D_08B6C740.count >= 6) {
                sceMpegAvcDecodeFlush(mpeg);
                func_08915E68(flag);
                goto end;
            }
        }
        if (func_08918028(file) == 1 && sceMpegRingbufferAvailableSize(ring) == 0x3C0) {
            func_08916E30(flag, 0x20);
            for (;;) {
                ret = Movie_StopVideo(mpeg, video);
                if (ret < 0) goto fail;
                if (ret == 0) goto end;
                func_08916F8C(flag);
            }
        }
        ret = func_08915E28(flag);
        if (ret) goto fail;
        if (D_08A2A118 == 1) {
            ret = Movie_DecodeAudio(mpeg, au, video, D_08A2A15C);
            if (ret >= 0) D_08A2A15C = 0;
            else if (ret != (int)0x80618001) goto fail;
        }
        ret = Movie_DecodeVideo(mpeg, au, video);
        if (ret != (int)0x80618001 && ret < 0) goto fail;
        func_08916F8C(flag);
        sceKernelCheckCallback();
    }
fail:
    func_08915E68(flag);
end:
    return ret;
}
#ifdef __cplusplus
}
#endif
