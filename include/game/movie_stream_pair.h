#ifndef GAME_MOVIE_STREAM_PAIR_H
#define GAME_MOVIE_STREAM_PAIR_H

#include "game/ref.h"

typedef struct MovieAu {
    int f0;
    int pts;
} MovieAu;

typedef struct MovieStreamPair {
    REF(void) videoStream;
    REF(MovieAu) videoAu;
    REF(void) audioStream;
    REF(MovieAu) audioAu;
} MovieStreamPair;

#endif
