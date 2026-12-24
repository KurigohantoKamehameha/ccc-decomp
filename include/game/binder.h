#ifndef GAME_BINDER_H
#define GAME_BINDER_H

#include "game/vec.h"

typedef struct Binder {
    int binder;
    int work;
    int workSize;
    int bindId;
    int f10;
    int bindState;
    int switching;
    int switchState;
    unsigned char usesSaved;
    char pad21[0x3];
    int errorKind;
    unsigned char errorShown;
    unsigned char usesNotice;
    char pad2A[0x2];
} Binder;

#endif
