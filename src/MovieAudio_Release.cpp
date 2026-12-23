#include "game/movie_audio.h"

#ifdef __cplusplus
extern "C" {
#endif
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
int sceKernelDeleteSema(int);
extern void *D_08AEFDCC[2];
int MovieAudio_Release(struct MovieAudio *s) {
    int i;
    sceKernelDeleteSema(s->sema);
    if (((void **)s->buffers)) {
        for (i = 0; i < s->bufferCount; i++) {
            if (((void **)s->buffers)[i]) {
                Heap_FreeOrFail(Heap_Get(3), ((void **)s->buffers)[i]);
                ((void **)s->buffers)[i] = 0;
            }
        }
        Heap_FreeOrFail(Heap_Get(3), ((void **)s->buffers));
        s->buffers = (void *)(0);
    }
    if (((void *)s->work)) {
        Heap_FreeOrFail(Heap_Get(3), ((void *)s->work));
        s->work = (void *)(0);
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
