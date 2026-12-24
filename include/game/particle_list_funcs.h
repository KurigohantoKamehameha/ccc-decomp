#ifndef GAME_PARTICLE_LIST_FUNCS_H
#define GAME_PARTICLE_LIST_FUNCS_H

struct Particle;
struct ParticleList;
struct ParticleSpawn;

extern "C" {
Particle *ParticleList_First(ParticleList *particleList);
int ParticleList_Free(int a, int b, int c, int d);
void ParticleList_FreeAll(void *arg0, int arg1, int arg2, int arg3);
void ParticleList_Init(ParticleList *particleList);
Particle *ParticleList_Next(ParticleList *particleList);
void ParticleList_RemoveCurrentStub(int arg0);
void ParticleList_Spawn(void *s1, ParticleSpawn *particleSpawn);
}

#endif
