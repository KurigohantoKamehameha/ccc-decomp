#include "game/emitter_pool_funcs.h"
#include "game/emitter_funcs.h"
#ifdef __cplusplus
extern "C" {
#endif

float EffectTrack_GetMaxLife(void *track)
{
    float life;
    float maxLife;
    int emitter;
    int index;
    void *cursor;

    maxLife = 0.0f;
    index = 0;
    cursor = track;
    do {
        emitter = EmitterPool_Get(((*(short *)((char *)cursor + 8))));
        if (emitter != 0) {
            life = Emitter_GetMaxLife(emitter);
            if (!(life <= maxLife)) {
                maxLife = life;
            }
        }
        index += 1;
        cursor += 2;
    } while (index < 0x20);
    return maxLife;
}

#ifdef __cplusplus
}
#endif
