#ifndef GAME_PARTICLE_POOL_FUNCS_H
#define GAME_PARTICLE_POOL_FUNCS_H

typedef struct Particle Particle;

#ifdef __cplusplus
extern "C" {
#endif
void ParticlePool_Free(int index);
void ParticlePool_FreeIndex(int index);
void ParticlePool_FreeParticle(Particle *particle);
int ParticlePool_Get(int index);
int ParticlePool_GetColor(short index);
int ParticlePool_GetMatrix(int index);
int ParticlePool_GetMatrixOrNull(int index);
char *ParticlePool_Init(int base, int capacity);
char *ParticlePool_InitList(char *base, int capacity);
int ParticlePool_New(int spawn);
Particle *ParticlePool_Take(int arg0);
#ifdef __cplusplus
}
#endif

#endif
