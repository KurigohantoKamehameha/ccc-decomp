#ifndef GAME_MOVIE_RING_H
#define GAME_MOVIE_RING_H

#include "game/ref.h"
#include "game/vec.h"

enum MovieRingState {
    MOVIE_RING_READING = 1,
    MOVIE_RING_FAILED = 2,
    MOVIE_RING_DONE = 3
};

typedef struct MovieRing {
    int streamSize;
    int state;
    REF(void) ring;
    int sync;
} MovieRing;

#endif
