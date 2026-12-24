#ifndef GAME_INSTALL_H
#define GAME_INSTALL_H

#include "game/vec.h"

typedef struct Install {
    int size;
    int language;
    int buttonSwap;
    int graphicsThread;
    int accessThread;
    int fontThread;
    int soundThread;
    int result;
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
