#include "game/effect.h"

typedef struct O { char p[0xA8]; int kind; char q[0xC4 - 0xAC]; float startTime; float endTime; float time; char r[0xD4 - 0xD0]; signed char flags; signed char flags2; char s[0xDA - 0xD6]; short parentEmitter; char u[0xEA - 0xDC]; unsigned short particleCount; } O;

Effect *EffectContext_GetEffect(void);
void EffectTime_SetStep(float);
void EffectTime_SetKind(int);
void EffectTime_SetTag(int);
void Emitter_UpdateSpawn(O *);
void Emitter_UpdateParticles(O *);
void Emitter_PrepareDraw(O *, int);
void Emitter_BuildQuads(O *);
void Emitter_Update(O *o, float dt)
{
    Effect *x;
    if (o) {
        if (!(o->time < o->startTime) || o->parentEmitter >= 0) {
            x = EffectContext_GetEffect();
            EffectTime_SetStep(dt);
            EffectTime_SetKind(o->kind);
            EffectTime_SetTag(x->tag);
            if (o->parentEmitter >= 0 || (o->flags & 2) || (o->flags & 1) || o->time < o->endTime || !(o->flags2 & 0x20)) {
                Emitter_UpdateSpawn(o);
                Emitter_UpdateParticles(o);
                Emitter_PrepareDraw(o, x->tracks);
                Emitter_BuildQuads(o);
            } else if (o->particleCount == 0) {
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
