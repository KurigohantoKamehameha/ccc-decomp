#ifndef GAME_FILE_BUFFER_H
#define GAME_FILE_BUFFER_H

#include "game/vec.h"

typedef struct FileBuffer {
    int f0;
    int f4;
    int f8;
    unsigned char fC;
    unsigned char fD;
    char padE[0x2];
    int alignment;
    int heapId;
    void *vtable;
} FileBuffer;

#endif
