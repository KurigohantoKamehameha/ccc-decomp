#include "game/particle.h"

struct X { int a, b; int f8; };

struct X *EffectContext_GetEffect(void); void *EffectPack_CloneModel(int, int); void EffectModel_ClearVisible(void *); int func_08953544(int, int);
void Particle_InitModel(struct Particle *o){ int s; void *p; o->state |= 4; s = EffectContext_GetEffect()->f8; p = o->model = EffectPack_CloneModel(s, o->texture); if (p) { EffectModel_ClearVisible(p); if (o->previousTexture >= 0) o->f1A8 = func_08953544(s, o->texture); } }
