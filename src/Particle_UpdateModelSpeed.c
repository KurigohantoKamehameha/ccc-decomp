struct X { int a; };
struct O { char p[0x1A4]; struct X *f1A4; int f1A8; };
float EffectTime_GetParticleStep(struct O *); void EffectModel_SetSpeed(struct X *, float, int);
void Particle_UpdateModelSpeed(struct O *o){ struct X *p = o->f1A4; if (p) { int b = o->f1A8; EffectModel_SetSpeed(p, EffectTime_GetParticleStep(o), b); } }
