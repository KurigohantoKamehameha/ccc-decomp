#ifndef GAME_MOVIE_RING_H
#define GAME_MOVIE_RING_H

#include "game/vec.h"

typedef struct MovieRing {
    int packetCount;
    int f4;
    void *ring;
    int fC;
} MovieRing;

#endif
