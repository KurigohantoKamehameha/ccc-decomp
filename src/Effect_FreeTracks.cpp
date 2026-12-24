#include "game/effect_funcs.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_track_pool_funcs.h"
#include "game/vfpu_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Effect_FreeTracks(Effect *effect)
{
    int temp_a0;
    int var_s2;
    void *var_s1;

    var_s2 = 0;
    var_s1 = effect;
    do {
        EffectTrackPool_Free((*(short *)((char *)var_s1 + 0x92)));
        var_s2 += 1;
        var_s1 = (void *)((signed char *)var_s1 + 2);
    } while (var_s2 < 0x20);
    sceVfpuMemset((unsigned char *)(void *)((signed char *)effect + 0x92), -1, 0x40);
    temp_a0 = (*(int *)((char *)effect + 0xD8));
    (*(signed char *)((char *)effect + 0xD2)) = 0;
    if (temp_a0 != 0) {
        EffectHeap_Free((void *)temp_a0);
        (*(int *)((char *)effect + 0xD8)) = 0;
    }
}

#ifdef __cplusplus
}
#endif
