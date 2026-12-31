#ifndef GAME_MOVIE_AUDIO_H
#define GAME_MOVIE_AUDIO_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct MovieAudio {
    int sema;
    REF(void) buffers;
    REF(void) times;
    int writeIndex;
    int readIndex;
    int filledCount;
    int bufferCount;
    int bufferSize;
    int sync;
    int lastTime;
} MovieAudio;

#endif
