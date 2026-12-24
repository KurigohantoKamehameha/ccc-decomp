#include "game/emitter.h"
#include "game/effect.h"
#include "game/effect_context_funcs.h"
#include "game/effect_time_funcs.h"
#include "game/emitter_funcs.h"

extern "C" {
void Emitter_Update(Emitter *o, float dt)
{
    Effect *x;
    if (o) {
        if (!(o->time < o->startTime) || o->parentEmitter >= 0) {
            x = (Effect *)EffectContext_GetEffect();
            EffectTime_SetStep(dt);
            EffectTime_SetKind(o->kind);
            EffectTime_SetTag(x->tag);
            if (o->parentEmitter >= 0 || (o->flags & 2) || (o->flags & 1) || o->time < o->endTime ||
                !(o->flags2 & 0x20)) {
                Emitter_UpdateSpawn(o);
                Emitter_UpdateParticles(o);
                Emitter_PrepareDraw(o, x->tracks);
                Emitter_BuildQuads(o);
            } else if (o->particles.count == 0) {
                o->flags |= 4;
            } else {
                Emitter_UpdateParticles(o);
                Emitter_PrepareDraw(o, x->tracks);
                Emitter_BuildQuads(o);
            }
        }
        o->time += dt;
    }
}
}
