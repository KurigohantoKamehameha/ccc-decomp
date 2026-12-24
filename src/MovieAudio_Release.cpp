#include "game/movie_audio.h"
#include "game/heap_funcs.h"
#include "game/movie_audio_funcs.h"
#include "game/movie_audio_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
int sceKernelDeleteSema(int);

int MovieAudio_Release(MovieAudio *movieAudio)
{
    int i;
    sceKernelDeleteSema(movieAudio->sema);
    if (((void **)movieAudio->buffers)) {
        for (i = 0; i < movieAudio->bufferCount; i++) {
            if (((void **)movieAudio->buffers)[i]) {
                Heap_FreeOrFail(Heap_Get(3), ((void **)movieAudio->buffers)[i]);
                ((void **)movieAudio->buffers)[i] = 0;
            }
        }
        Heap_FreeOrFail(Heap_Get(3), ((void **)movieAudio->buffers));
        movieAudio->buffers = (void *)(0);
    }
    if (((void *)movieAudio->times)) {
        Heap_FreeOrFail(Heap_Get(3), ((void *)movieAudio->times));
        movieAudio->times = (void *)(0);
    }
    for (i = 0; i < 2; i++) {
        if (g_MovieAudioOutput[i]) {
            Heap_FreeOrFail(Heap_Get(3), g_MovieAudioOutput[i]);
            g_MovieAudioOutput[i] = 0;
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
