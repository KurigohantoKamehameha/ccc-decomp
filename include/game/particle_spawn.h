#ifndef GAME_PARTICLE_SPAWN_H
#define GAME_PARTICLE_SPAWN_H

#include "game/vec.h"
#include "game/emitter.h"


typedef struct ParticleSpawn {
    Emitter *emitter;
    Vec3 origin;
    Vec3 position;
    Vec3 velocity;
    float time;
    short parent;
    unsigned char index;
} ParticleSpawn;

#endif
