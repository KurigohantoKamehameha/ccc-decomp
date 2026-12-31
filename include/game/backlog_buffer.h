#ifndef GAME_BACKLOG_BUFFER_H
#define GAME_BACKLOG_BUFFER_H

#include "game/ref.h"


typedef struct BacklogBuffer {
    int head;
    int capacity;
    int count;
    int fC;
    int font;
    REF(const char) lines[1];
} BacklogBuffer;

#endif
