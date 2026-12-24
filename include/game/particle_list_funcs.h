#ifndef GAME_PARTICLE_LIST_FUNCS_H
#define GAME_PARTICLE_LIST_FUNCS_H

typedef struct Particle Particle;
typedef struct ParticleList ParticleList;
typedef struct ParticleListView ParticleListView;
typedef struct ParticleSpawn ParticleSpawn;

#ifdef __cplusplus
extern "C" {
#endif
Particle *ParticleList_First(ParticleList *particleList);
int ParticleList_Free(int a);
void ParticleList_FreeAll(void *arg0, int arg1, int arg2, int arg3);
void ParticleList_Init(ParticleList *particleList);
Particle *ParticleList_Next(ParticleList *particleList);
void ParticleList_RemoveCurrent(ParticleListView *s);
void ParticleList_RemoveCurrentStub(int arg0);
void ParticleList_Spawn(void *s1, ParticleSpawn *particleSpawn);
#ifdef __cplusplus
}
#endif

#endif
