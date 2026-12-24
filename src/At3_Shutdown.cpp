#include "game/at3_funcs.h"
#include "game/heap_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int sceKernelWaitThreadEnd(int, int);
extern int g_At3StreamBuffers;
extern int g_At3OutputBuffers;
extern int g_At3Threads;

int At3_Shutdown(void)
{
    int *var_s0;
    int *var_s1;
    int *var_s2;
    int temp_a0;
    int var_s3;

    var_s3 = 0;
    var_s2 = &g_At3Threads;
    var_s1 = &g_At3StreamBuffers;
    var_s0 = &g_At3OutputBuffers;
    do {
        temp_a0 = *var_s2;
        if (temp_a0 > 0) {
            sceKernelWaitThreadEnd(temp_a0, 0);
        }
        if (*var_s1 != 0) {
            Heap_FreeOrFail(Heap_Get(0), (void *)(*var_s1));
            *var_s1 = 0;
        }
        if (*var_s0 != 0) {
            Heap_FreeOrFail(Heap_Get(0), (void *)(*var_s0));
            *var_s0 = 0;
        }
        var_s3 += 1;
        var_s2 = (int *)((signed char *)var_s2 + 4);
        var_s1 = (int *)((signed char *)var_s1 + 4);
        var_s0 = (int *)((signed char *)var_s0 + 4);
    } while (var_s3 < 2);
    return 0;
}

#ifdef __cplusplus
}
#endif
