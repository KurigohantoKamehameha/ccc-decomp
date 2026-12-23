struct S { int sema; void **a; void *b; int c[3]; int n; };
#ifdef __cplusplus
extern "C" {
#endif
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
int sceKernelDeleteSema(int);
extern void *D_08AEFDCC[2];
int MovieAudio_Release(struct S *s) {
    int i;
    sceKernelDeleteSema(s->sema);
    if (s->a) {
        for (i = 0; i < s->n; i++) {
            if (s->a[i]) {
                Heap_FreeOrFail(Heap_Get(3), s->a[i]);
                s->a[i] = 0;
            }
        }
        Heap_FreeOrFail(Heap_Get(3), s->a);
        s->a = 0;
    }
    if (s->b) {
        Heap_FreeOrFail(Heap_Get(3), s->b);
        s->b = 0;
    }
    for (i = 0; i < 2; i++) {
        if (D_08AEFDCC[i]) {
            Heap_FreeOrFail(Heap_Get(3), D_08AEFDCC[i]);
            D_08AEFDCC[i] = 0;
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
