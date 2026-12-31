#ifndef GAME_PARTICLE_LIST_FUNCS_H
#define GAME_PARTICLE_LIST_FUNCS_H

#include "game/addr.h"

typedef struct Particle Particle;
typedef struct ParticleList ParticleList;
typedef struct ParticleListView ParticleListView;
typedef struct ParticleSpawn ParticleSpawn;

#ifdef __cplusplus
extern "C" {
#endif
Particle *ParticleList_First(ParticleList *particleList);
void ParticleList_Free(Addr particleList);
void ParticleList_FreeAll(void *particleList);
void ParticleList_Init(ParticleList *particleList);
Particle *ParticleList_Next(ParticleList *particleList);
void ParticleList_RemoveCurrent(ParticleListView *particleList);
void ParticleList_RemoveCurrentStub(int arg0);
void ParticleList_Spawn(void *particleList, ParticleSpawn *particleSpawn);
#ifdef __cplusplus
}
#endif

#endif
