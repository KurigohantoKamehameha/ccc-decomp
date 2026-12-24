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

int Movie_InitFrameBuffer(MovieVideo *movieVideo, void *mpeg, int count, int format, int e)
{
    int ret = 0, i, size;
    char *base;
    movieVideo->frames = (void *)(0);
    movieVideo->times = (void *)(0);
    movieVideo->mpeg = (void *)(mpeg);
    movieVideo->frameCount = count;
    movieVideo->thread = e;
    movieVideo->sema = sceKernelCreateSema(D_08A1D360, 0, 1, 1, 0);
    movieVideo->event = sceKernelCreateEventFlag(D_08A1D36C, 0x200, 0, 0);
    movieVideo->frames = (void *)((void **)Heap_NewOrFail(Heap_Get(3), movieVideo->frameCount * 4, 2, 0x10, D_08A1D380, 0x9D));
    if (!((void **)movieVideo->frames)) {
        ret = -1;
        goto fail;
    }
    for (i = 0; i < movieVideo->frameCount; i++)
        ((void **)movieVideo->frames)[i] = 0;
    ret = sceMpegAvcQueryYCbCrSize(((void *)movieVideo->mpeg), 1, 480, 272, &size);
    if (ret)
        goto fail;
    for (i = 0; i < movieVideo->frameCount; i++) {
        ((void **)movieVideo->frames)[i] = Heap_NewOrFail(Heap_Get(3), size, 2, 0x40, D_08A1D380, 0x9D);
        if (!((void **)movieVideo->frames)[i]) {
            ret = -1;
            goto fail;
        }
    }
    for (i = 0; i < movieVideo->frameCount; i++) {
        ret = sceMpegAvcInitYCbCr(((void *)movieVideo->mpeg), 1, 480, 272, ((void **)movieVideo->frames)[i]);
        if (ret)
            goto fail;
    }
    movieVideo->times = (void *)(Heap_NewOrFail(Heap_Get(3), movieVideo->frameCount * 4, 2, 0x10, D_08A1D380, 0x9D));
    if (!((void *)movieVideo->times)) {
        ret = -1;
        goto fail;
    }
    base = (char *)sceGeEdramGetAddr();
    movieVideo->pixelFormat = format;
    if (MovieVideo_ClearWindow(movieVideo)) {
        ret = -1;
        goto fail;
    }
    if (movieVideo->pixelFormat == 3)
        base += 0x154000;
    else
        base += 0xCC000;
    movieVideo->frameBuffer = (void *)(base);
    goto end;
fail:
    if (((void **)movieVideo->frames)) {
        for (i = 0; i < movieVideo->frameCount; i++) {
            if (((void **)movieVideo->frames)[i]) {
                Heap_FreeOrFail(Heap_Get(3), ((void **)movieVideo->frames)[i]);
                ((void **)movieVideo->frames)[i] = 0;
            }
        }
        Heap_FreeOrFail(Heap_Get(3), ((void **)movieVideo->frames));
        movieVideo->frames = (void *)(0);
    }
    if (((void *)movieVideo->times)) {
        Heap_FreeOrFail(Heap_Get(3), ((void *)movieVideo->times));
        movieVideo->times = (void *)(0);
    }
end:
    return ret;
}
#ifdef __cplusplus
}
#endif
