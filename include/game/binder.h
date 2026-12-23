#ifndef GAME_BINDER_H
#define GAME_BINDER_H

#include "game/vec.h"

typedef struct Binder {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int switching;
    int f1C;
    unsigned char f20;
    char pad21[0x3];
    int errorKind;
    unsigned char f28;
    unsigned char f29;
    char pad2A[0x2];
} Binder;

#endif
