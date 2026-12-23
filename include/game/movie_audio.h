#ifndef GAME_MOVIE_AUDIO_H
#define GAME_MOVIE_AUDIO_H

#include "game/vec.h"

typedef struct MovieAudio {
    int sema;
    void *buffers;
    void *work;
    int fC;
    int readIndex;
    int f14;
    int bufferCount;
    int bufferSize;
    int f20;
} MovieAudio;

#endif
