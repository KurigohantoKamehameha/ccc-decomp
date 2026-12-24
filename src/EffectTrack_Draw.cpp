#include "game/emitter.h"
#include "game/effect.h"
#include "game/effect_track.h"
#include "game/effect_track_funcs.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"

extern "C" {
void EffectTrack_Draw(EffectTrack *effectTrack, Effect *p)
{
    int i;
    for (i = 0; i < effectTrack->emitterCount; i++) {
        Emitter *u = (Emitter *)EmitterPool_Get(effectTrack->emitterIds[i]);
        if (!u)
            continue;
        if (u->particles.count == 0)
            continue;
        if (u->kind == 3)
            continue;
        if (p->color.w == 0.0f && u->kind != 5)
            continue;
        Emitter_Draw(u, (int)p->tracks);
    }
}
}
