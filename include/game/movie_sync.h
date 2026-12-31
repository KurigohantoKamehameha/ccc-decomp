#ifndef GAME_MOVIE_SYNC_H
#define GAME_MOVIE_SYNC_H

#include "game/ref.h"
#include "game/vec.h"

enum MovieFlag {
    MOVIE_FLAG_VIDEO_START = 0x4,
    MOVIE_FLAG_AUDIO_START = 0x8,
    MOVIE_FLAG_READ_END = 0x10,
    MOVIE_FLAG_STREAM_END = 0x20,
    MOVIE_FLAG_VIDEO_END = 0x40,
    MOVIE_FLAG_AUDIO_END = 0x80,
    MOVIE_FLAG_STOP_ALL = 0xFF,
    MOVIE_FLAG_ERROR = 0x800,
    MOVIE_FLAG_READ_FAILED = 0xC00
};

typedef struct MovieSync {
    int eventFlag;
    REF(void) flags;
} MovieSync;

#endif
