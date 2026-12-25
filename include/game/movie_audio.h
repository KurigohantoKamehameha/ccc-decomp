#ifndef GAME_MOVIE_AUDIO_H
#define GAME_MOVIE_AUDIO_H

#include "game/vec.h"

typedef struct MovieAudio {
    int sema;
    void *buffers;
    void *times;
    int writeIndex;
    int readIndex;
    int filledCount;
    int bufferCount;
    int bufferSize;
    int sync;
    int lastTime;
} MovieAudio;

#endif
