typedef struct O { char p[0xA8]; int fA8; char q[0xC4 - 0xAC]; float end; float lim; float t; char r[0xD4 - 0xD0]; signed char fD4; signed char fD5; char s[0xDA - 0xD6]; short fDA; char u[0xEA - 0xDC]; unsigned short fEA; } O;
typedef struct X { char p[8]; int f8; char q[0xD4 - 0xC]; int fD4; } X;
X *EffectContext_GetEffect(void);
void EffectTime_SetStep(float);
void EffectTime_SetKind(int);
void EffectTime_SetTag(int);
void Emitter_UpdateSpawn(O *);
void Emitter_UpdateParticles(O *);
void Emitter_PrepareDraw(O *, int);
void Emitter_BuildQuads(O *);
void Emitter_Update(O *o, float dt)
{
    X *x;
    if (o) {
        if (!(o->t < o->end) || o->fDA >= 0) {
            x = EffectContext_GetEffect();
            EffectTime_SetStep(dt);
            EffectTime_SetKind(o->fA8);
            EffectTime_SetTag(x->fD4);
            if (o->fDA >= 0 || (o->fD4 & 2) || (o->fD4 & 1) || o->t < o->lim || !(o->fD5 & 0x20)) {
                Emitter_UpdateSpawn(o);
                Emitter_UpdateParticles(o);
                Emitter_PrepareDraw(o, x->f8);
                Emitter_BuildQuads(o);
            } else if (o->fEA == 0) {
                o->fD4 |= 4;
            } else {
                Emitter_UpdateParticles(o);
                Emitter_PrepareDraw(o, x->f8);
                Emitter_BuildQuads(o);
            }
        }
        o->t += dt;
    }
}
