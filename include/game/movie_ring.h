#ifndef GAME_MOVIE_RING_H
#define GAME_MOVIE_RING_H

#include "game/vec.h"

typedef struct MovieRing {
    int packetCount;
    int state;
    void *ring;
    int sync;
} MovieRing;

#endif
