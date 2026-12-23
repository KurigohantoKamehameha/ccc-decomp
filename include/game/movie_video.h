#ifndef GAME_MOVIE_VIDEO_H
#define GAME_MOVIE_VIDEO_H

#include "game/vec.h"

typedef struct MovieVideo {
    int sema;
    int event;
    void *frames;
    void *frameBuffer;
    void *work;
    int f14;
    int readIndex;
    int queued;
    int frameCount;
    int pixelFormat;
    int f28;
    int scale;
    int f30;
    int f34;
    void *mpeg;
    int thread;
} MovieVideo;

#endif
