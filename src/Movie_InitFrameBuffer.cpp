struct FrameBuf { int sema; int event; void **ycbcr; char *base; void *f10; char pad14[0xC]; int count; int format; char pad28[0x10]; void *mpeg; int f3C; };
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
int MovieVideo_ClearWindow(struct FrameBuf *);
int Movie_InitFrameBuffer(struct FrameBuf *fb, void *mpeg, int count, int format, int e) {
    int ret = 0, i, size;
    char *base;
    fb->ycbcr = 0; fb->f10 = 0; fb->mpeg = mpeg; fb->count = count; fb->f3C = e;
    fb->sema = sceKernelCreateSema(D_08A1D360, 0, 1, 1, 0);
    fb->event = sceKernelCreateEventFlag(D_08A1D36C, 0x200, 0, 0);
    fb->ycbcr = (void **)Heap_NewOrFail(Heap_Get(3), fb->count * 4, 2, 0x10, D_08A1D380, 0x9D);
    if (!fb->ycbcr) { ret = -1; goto fail; }
    for (i = 0; i < fb->count; i++) fb->ycbcr[i] = 0;
    ret = sceMpegAvcQueryYCbCrSize(fb->mpeg, 1, 480, 272, &size);
    if (ret) goto fail;
    for (i = 0; i < fb->count; i++) {
        fb->ycbcr[i] = Heap_NewOrFail(Heap_Get(3), size, 2, 0x40, D_08A1D380, 0x9D);
        if (!fb->ycbcr[i]) { ret = -1; goto fail; }
    }
    for (i = 0; i < fb->count; i++) {
        ret = sceMpegAvcInitYCbCr(fb->mpeg, 1, 480, 272, fb->ycbcr[i]);
        if (ret) goto fail;
    }
    fb->f10 = Heap_NewOrFail(Heap_Get(3), fb->count * 4, 2, 0x10, D_08A1D380, 0x9D);
    if (!fb->f10) { ret = -1; goto fail; }
    base = (char *)sceGeEdramGetAddr();
    fb->format = format;
    if (MovieVideo_ClearWindow(fb)) { ret = -1; goto fail; }
    if (fb->format == 3) base += 0x154000;
    else base += 0xCC000;
    fb->base = base;
    goto end;
fail:
    if (fb->ycbcr) {
        for (i = 0; i < fb->count; i++) {
            if (fb->ycbcr[i]) {
                Heap_FreeOrFail(Heap_Get(3), fb->ycbcr[i]);
                fb->ycbcr[i] = 0;
            }
        }
        Heap_FreeOrFail(Heap_Get(3), fb->ycbcr);
        fb->ycbcr = 0;
    }
    if (fb->f10) {
        Heap_FreeOrFail(Heap_Get(3), fb->f10);
        fb->f10 = 0;
    }
end:
    return ret;
}
#ifdef __cplusplus
}
#endif
