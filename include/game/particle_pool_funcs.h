#ifndef GAME_PARTICLE_POOL_FUNCS_H
#define GAME_PARTICLE_POOL_FUNCS_H

typedef struct Particle Particle;

#ifdef __cplusplus
extern "C" {
#endif
void ParticlePool_Free(int p0);
void ParticlePool_FreeIndex(int i);
void ParticlePool_FreeParticle(Particle *particle);
int ParticlePool_Get(int arg0);
int ParticlePool_GetColor(short arg0);
int ParticlePool_GetMatrix(int p0);
int ParticlePool_GetMatrixOrNull(int p0);
char *ParticlePool_Init(int a, int n);
char *ParticlePool_InitList(char *base, int n);
int ParticlePool_New(int k);
Particle *ParticlePool_Take(int arg0);
#ifdef __cplusplus
}
#endif

#endif
