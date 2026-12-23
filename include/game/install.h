#ifndef GAME_INSTALL_H
#define GAME_INSTALL_H

#include "game/vec.h"

typedef struct Install {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int phase;
    char pad20[0x10];
    int active;
    char pad34[0x524];
    unsigned char parentalLevel;
    char pad559[0x37];
    void *currentFile;
    int currentIndex;
    void *entries;
    int entryCount;
    int status;
} Install;

#endif
