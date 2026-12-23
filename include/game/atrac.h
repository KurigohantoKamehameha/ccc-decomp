#ifndef GAME_ATRAC_H
#define GAME_ATRAC_H

#include "game/vec.h"

typedef struct Atrac {
    int f0;
    void * f4;
    int f8;
    int channel;
    int f10;
    int f14;
    int volume;
    unsigned char f1C;
    char pad1D[0x7];
    unsigned char f24;
    char pad25[0x3];
    int f28[2];
    int f30;
    int f34;
    int f38;
    int f3C;
} Atrac;

#endif
