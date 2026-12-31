#ifndef GAME_FILE_BUFFER_H
#define GAME_FILE_BUFFER_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct FileBuffer {
    int data;
    int f4;
    int flags;
    unsigned char fC;
    unsigned char fD;
    char padE[0x2];
    int alignment;
    int heapId;
    REF(void) vtable;
} FileBuffer;

#endif
