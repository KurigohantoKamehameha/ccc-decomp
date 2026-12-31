#ifndef GAME_MOVIE_VIDEO_H
#define GAME_MOVIE_VIDEO_H

#include "game/ref.h"
#include "game/vec.h"

// Late frames are dropped and early ones wait for the audio.
enum MovieVideoMode {
    MOVIE_VIDEO_IN_SYNC = 1,
    MOVIE_VIDEO_LATE = 2,
    MOVIE_VIDEO_EARLY = 4,
    MOVIE_VIDEO_DRAINING = 0xFF
};

typedef struct MovieVideo {
    int sema;
    int event;
    REF(void) frames;
    REF(void) frameBuffer;
    REF(void) times;
    int writeIndex;
    int readIndex;
    int queued;
    int frameCount;
    int pixelFormat;
    int mode;
    int scale;
    int width;
    int height;
    REF(void) mpeg;
    int sync;
} MovieVideo;

#endif
