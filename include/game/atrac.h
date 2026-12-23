#ifndef GAME_ATRAC_H
#define GAME_ATRAC_H

#include "game/vec.h"

typedef struct Atrac {
    int name;
    void * heapBuffer;
    int bufferSize;
    int channel;
    int f10;
    int atracId;
    int volume;
    unsigned char f1C;
    char pad1D[0x3];
    int f20;
    unsigned char needsData;
    char pad25[0x3];
    int loopFiles[2];
    int loopIndex;
    int binder;
    int memFile;
    int memFileSize;
} Atrac;

#endif
