#include "game/emitter.h"
#include "game/effect.h"

extern "C" {
Effect *EffectContext_GetEffect(void);
void EffectTime_SetStep(float);
void EffectTime_SetKind(int);
void EffectTime_SetTag(int);
void Emitter_UpdateSpawn(Emitter *);
void Emitter_UpdateParticles(Emitter *);
void Emitter_PrepareDraw(Emitter *, int);
void Emitter_BuildQuads(Emitter *);

void Emitter_Update(Emitter *o, float dt)
{
    Effect *x;
    if (o) {
        if (!(o->time < o->startTime) || o->parentEmitter >= 0) {
            x = EffectContext_GetEffect();
            EffectTime_SetStep(dt);
            EffectTime_SetKind(o->kind);
            EffectTime_SetTag(x->tag);
            if (o->parentEmitter >= 0 || (o->flags & 2) || (o->flags & 1) || o->time < o->endTime ||
                !(o->flags2 & 0x20)) {
                Emitter_UpdateSpawn(o);
                Emitter_UpdateParticles(o);
                Emitter_PrepareDraw(o, (int)x->tracks);
                Emitter_BuildQuads(o);
            } else if (o->particles.count == 0) {
                o->flags |= 4;
            } else {
                Emitter_UpdateParticles(o);
                Emitter_PrepareDraw(o, (int)x->tracks);
                Emitter_BuildQuads(o);
            }
        }
        o->time += dt;
    }
}
}
