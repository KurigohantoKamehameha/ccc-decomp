#include "game/effect_track.h"
#include "game/emitter_pool_funcs.h"
#include "game/emitter_funcs.h"
#ifdef __cplusplus
extern "C" {
#endif

float EffectTrack_GetMaxLife(void *trackArg)
{
    EffectTrack *track = (EffectTrack *)trackArg;
    float maxLife = 0.0f;
    int index;
    for (index = 0; index < 0x20; index++) {
        int emitter = EmitterPool_Get(track->emitterIds[index]);
        if (emitter != 0) {
            float life = Emitter_GetMaxLife(emitter);
            if (!(life <= maxLife))
                maxLife = life;
        }
    }
    return maxLife;
}

#ifdef __cplusplus
}
#endif
