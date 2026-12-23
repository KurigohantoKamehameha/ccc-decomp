struct AudioBuf { int sema; void **bufs; void *work; int c[3]; int count; int size; int f20; };
extern "C" {
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
void Heap_FreeOrFail(void *, void *);
int func_08999EF8(int, int);
int sceKernelCreateSema(const char *, int, int, int, void *);
extern const char D_08A1D3B8[1], D_08A1D3C8[1];
extern void *D_08AEFDCC[2];
extern int D_08AEFDC8;
int MovieAudio_Init(struct AudioBuf *a, int size, int count, int x) {
    int i;
    int ret;
    a->bufs = 0;
    a->work = 0;
    a->size = size;
    a->count = count;
    a->f20 = x;
    D_08AEFDCC[0] = 0;
    D_08AEFDCC[1] = 0;
    ret = 0;
    if (func_08999EF8(0, 0x800)) { ret = -1; goto fail; }
    a->sema = sceKernelCreateSema(D_08A1D3B8, 0, 1, 1, 0);
    a->bufs = (void **)Heap_NewOrFail(Heap_Get(3), a->count * 4, 2, 0x10, D_08A1D3C8, 0x9D);
    if (!a->bufs) { ret = -1; goto fail; }
    for (i = 0; i < a->count; i++) a->bufs[i] = 0;
    for (i = 0; i < a->count; i++) {
        a->bufs[i] = Heap_NewOrFail(Heap_Get(3), a->size, 2, 0x40, D_08A1D3C8, 0x9D);
        if (!a->bufs[i]) { ret = -1; goto fail; }
    }
    a->work = Heap_NewOrFail(Heap_Get(3), a->count * 4, 2, 0x10, D_08A1D3C8, 0x9D);
    if (!a->work) { ret = -1; goto fail; }
    for (i = 0; i < 2; i++) {
        D_08AEFDCC[i] = Heap_NewOrFail(Heap_Get(3), a->size, 2, 0x10, D_08A1D3C8, 0x9D);
        if (!D_08AEFDCC[i]) goto fail;
    }
    D_08AEFDC8 = 0x1053;
    goto end;
fail:
    if (a->bufs) {
        for (i = 0; i < a->count; i++) {
            if (a->bufs[i]) {
                Heap_FreeOrFail(Heap_Get(3), a->bufs[i]);
                a->bufs[i] = 0;
            }
        }
        Heap_FreeOrFail(Heap_Get(3), a->bufs);
        a->bufs = 0;
    }
    if (a->work) {
        Heap_FreeOrFail(Heap_Get(3), a->work);
        a->work = 0;
    }
    for (i = 0; i < 2; i++) {
        if (D_08AEFDCC[i]) {
            Heap_FreeOrFail(Heap_Get(3), D_08AEFDCC[i]);
            D_08AEFDCC[i] = 0;
        }
    }
end:
    return ret;
}
}
