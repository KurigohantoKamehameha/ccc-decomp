#ifndef GAME_TITLE_SCREEN_H
#define GAME_TITLE_SCREEN_H

#include "game/file_ref.h"

typedef struct Title {
    char pad0[0x14];
    char f14[4];
    char pad18[0x1C];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    int f48;
    char pad4C[0x4];
    int f50;
    int f54;
    char pad58[0x8];
    void * f60;
    int f64;
    FileRef text;
    int effects[6];
    int f8C;
    char pad90[0x8];
    int f98;
    int f9C;
    int fA0;
    int fA4;
    int fA8;
    int fAC;
} Title;

#endif
