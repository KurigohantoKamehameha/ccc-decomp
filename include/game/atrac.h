#ifndef GAME_ATRAC_H
#define GAME_ATRAC_H

#include "game/vec.h"

typedef struct AtracFile {
    int data;
    int size;
} AtracFile;

typedef struct Atrac {
    const char *name;
    void * heapBuffer;
    int bufferSize;
    int channel;
    int f10;
    int atracId;
    int volume;
    unsigned char loop;
    char pad1D[0x3];
    int voiceId;
    unsigned char needsData;
    char pad25[0x3];
    int startSamples[2];
    int startIndex;
    int binder;
    AtracFile file;
} Atrac;

#endif
