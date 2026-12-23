#ifndef GAME_MOVIE_TIME_H
#define GAME_MOVIE_TIME_H

#include "game/vec.h"

typedef struct MovieTime {
    int f0;
    int f4;
    int *buffer;
    int writeIndex;
    int readIndex;
    int count;
    int capacity;
    int time;
} MovieTime;

#endif
