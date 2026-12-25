#include "game/emitter_pool_funcs.h"
#include "game/emitter_funcs.h"
#ifdef __cplusplus
extern "C" {
#endif

float EffectTrack_GetMaxLife(void *arg0)
{
    float temp_f0;
    float var_f20;
    int temp_v0;
    int var_s1;
    void *var_s0;

    var_f20 = 0.0f;
    var_s1 = 0;
    var_s0 = arg0;
    do {
        temp_v0 = EmitterPool_Get(((*(short *)((char *)var_s0 + 8))));
        if (temp_v0 != 0) {
            temp_f0 = Emitter_GetMaxLife(temp_v0);
            if (!(temp_f0 <= var_f20)) {
                var_f20 = temp_f0;
            }
        }
        var_s1 += 1;
        var_s0 += 2;
    } while (var_s1 < 0x20);
    return var_f20;
}

#ifdef __cplusplus
}
#endif
