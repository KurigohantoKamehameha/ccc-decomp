#ifndef GAME_MOVIE_TIME_H
#define GAME_MOVIE_TIME_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct MovieTime {
    int video;
    int audio;
    REF(int) buffer;
    int writeIndex;
    int readIndex;
    int count;
    int capacity;
    int time;
} MovieTime;

#endif
