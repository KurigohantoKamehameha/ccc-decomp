#ifndef GAME_MOVIE_TIME_H
#define GAME_MOVIE_TIME_H

#include "game/vec.h"

typedef struct MovieTime {
    int video;
    int audio;
    int *buffer;
    int writeIndex;
    int readIndex;
    int count;
    int capacity;
    int time;
} MovieTime;

#endif
