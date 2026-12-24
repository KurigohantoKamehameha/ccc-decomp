#ifndef GAME_MOVIE_VIDEO_H
#define GAME_MOVIE_VIDEO_H

#include "game/vec.h"

typedef struct MovieVideo {
    int sema;
    int event;
    void *frames;
    void *frameBuffer;
    void *times;
    int writeIndex;
    int readIndex;
    int queued;
    int frameCount;
    int pixelFormat;
    int mode;
    int scale;
    int windowX;
    int windowY;
    void *mpeg;
    int thread;
} MovieVideo;

#endif
