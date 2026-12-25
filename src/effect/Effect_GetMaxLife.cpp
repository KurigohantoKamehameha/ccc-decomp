#include "game/effect_track_pool_funcs.h"
#include "game/effect_track_funcs.h"
#ifdef __cplusplus
extern "C" {
#endif

float Effect_GetMaxLife(void *effect)
{
    float life;
    float maxLife;
    int track;
    int index;
    void *cursor;

    maxLife = 0.0f;
    if ((int)(*(unsigned char *)((char *)effect + 0xD2)) > 0) {
        index = 0;
        cursor = effect;
        do {
            track = EffectTrackPool_Get(((*(short *)((char *)cursor + 0x92))));
            if (track != 0) {
                life = EffectTrack_GetMaxLife(track);
                if (!(life <= maxLife)) {
                    maxLife = life;
                }
            }
            index += 1;
            cursor += 2;
        } while (index < 0x20);
    }
    return maxLife;
}

#ifdef __cplusplus
}
#endif
