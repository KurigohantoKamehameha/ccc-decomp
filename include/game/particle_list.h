#ifndef GAME_PARTICLE_LIST_H
#define GAME_PARTICLE_LIST_H

#include "game/vec.h"

typedef struct ParticleList {
    short current;
    short previous;
    short nextIndex;
    short first;
    short next;
    unsigned short count;
} ParticleList;

#endif
