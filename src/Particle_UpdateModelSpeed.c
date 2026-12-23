#include "game/particle.h"

struct X { int a; };

float EffectTime_GetParticleStep(struct Particle *); void EffectModel_SetSpeed(struct X *, float, int);
void Particle_UpdateModelSpeed(struct Particle *o){ struct X *p = o->model; if (p) { int b = o->f1A8; EffectModel_SetSpeed(p, EffectTime_GetParticleStep(o), b); } }
