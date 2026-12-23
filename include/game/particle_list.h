#ifndef GAME_PARTICLE_LIST_H
#define GAME_PARTICLE_LIST_H

#include "game/vec.h"

typedef struct ParticleListNode {
    short current;
    short previous;
    short f4;
    short f6;
    short next;
    short wait;
} ParticleListNode;

#endif
