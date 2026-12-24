#include "game/movie_video.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const char D_08A1D360[1], D_08A1D36C[1], D_08A1D380[1];
int sceKernelCreateSema(const char *, int, int, int, void *);
int sceKernelCreateEventFlag(const char *, int, int, void *);
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
void Heap_FreeOrFail(void *, void *);
int sceMpegAvcQueryYCbCrSize(void *, int, int, int, int *);
int sceMpegAvcInitYCbCr(void *, int, int, int, void *);
void *sceGeEdramGetAddr(void);
int MovieVideo_ClearWindow(struct MovieVideo *);

int Movie_InitFrameBuffer(struct MovieVideo *fb, void *mpeg, int count, int format, int e)
{
    int ret = 0, i, size;
    char *base;
    fb->frames = (void *)(0);
    fb->times = (void *)(0);
    fb->mpeg = (void *)(mpeg);
    fb->frameCount = count;
    fb->thread = e;
    fb->sema = sceKernelCreateSema(D_08A1D360, 0, 1, 1, 0);
    fb->event = sceKernelCreateEventFlag(D_08A1D36C, 0x200, 0, 0);
    fb->frames = (void *)((void **)Heap_NewOrFail(Heap_Get(3), fb->frameCount * 4, 2, 0x10, D_08A1D380, 0x9D));
    if (!((void **)fb->frames)) {
        ret = -1;
        goto fail;
    }
    for (i = 0; i < fb->frameCount; i++)
        ((void **)fb->frames)[i] = 0;
    ret = sceMpegAvcQueryYCbCrSize(((void *)fb->mpeg), 1, 480, 272, &size);
    if (ret)
        goto fail;
    for (i = 0; i < fb->frameCount; i++) {
        ((void **)fb->frames)[i] = Heap_NewOrFail(Heap_Get(3), size, 2, 0x40, D_08A1D380, 0x9D);
        if (!((void **)fb->frames)[i]) {
            ret = -1;
            goto fail;
        }
    }
    for (i = 0; i < fb->frameCount; i++) {
        ret = sceMpegAvcInitYCbCr(((void *)fb->mpeg), 1, 480, 272, ((void **)fb->frames)[i]);
        if (ret)
            goto fail;
    }
    fb->times = (void *)(Heap_NewOrFail(Heap_Get(3), fb->frameCount * 4, 2, 0x10, D_08A1D380, 0x9D));
    if (!((void *)fb->times)) {
        ret = -1;
        goto fail;
    }
    base = (char *)sceGeEdramGetAddr();
    fb->pixelFormat = format;
    if (MovieVideo_ClearWindow(fb)) {
        ret = -1;
        goto fail;
    }
    if (fb->pixelFormat == 3)
        base += 0x154000;
    else
        base += 0xCC000;
    fb->frameBuffer = (void *)(base);
    goto end;
fail:
    if (((void **)fb->frames)) {
        for (i = 0; i < fb->frameCount; i++) {
            if (((void **)fb->frames)[i]) {
                Heap_FreeOrFail(Heap_Get(3), ((void **)fb->frames)[i]);
                ((void **)fb->frames)[i] = 0;
            }
        }
        Heap_FreeOrFail(Heap_Get(3), ((void **)fb->frames));
        fb->frames = (void *)(0);
    }
    if (((void *)fb->times)) {
        Heap_FreeOrFail(Heap_Get(3), ((void *)fb->times));
        fb->times = (void *)(0);
    }
end:
    return ret;
}
#ifdef __cplusplus
}
#endif
