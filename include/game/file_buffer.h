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
    int f10;
    int f14;
    void *vtable;
} FileBuffer;

#endif
