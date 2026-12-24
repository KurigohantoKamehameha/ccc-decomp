#ifndef GAME_CHOICE_H
#define GAME_CHOICE_H

#include "game/vec.h"

typedef struct Choice {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    void *mob;
    char pad4C[0x4];
    char surface[0x60];
    int step;
    int flags;
    int row;
    int rowCount;
    char text[7][64];
    unsigned char disabled[7];
    char pad287[0x1];
} Choice;

#endif
