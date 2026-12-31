#ifndef GAME_PARTICLE_POOL_FUNCS_H
#define GAME_PARTICLE_POOL_FUNCS_H

#include "game/addr.h"

typedef struct Particle Particle;

#ifdef __cplusplus
extern "C" {
#endif
void ParticlePool_Free(int index);
void ParticlePool_FreeIndex(int index);
void ParticlePool_FreeParticle(Particle *particle);
Addr ParticlePool_Get(int index);
Addr ParticlePool_GetColor(short index);
Addr ParticlePool_GetMatrix(int index);
Addr ParticlePool_GetMatrixOrNull(int index);
char *ParticlePool_Init(Addr base, int capacity);
char *ParticlePool_InitList(char *base, int capacity);
int ParticlePool_New(Addr spawn);
Particle *ParticlePool_Take(int arg0);
#ifdef __cplusplus
}
#endif

#endif
