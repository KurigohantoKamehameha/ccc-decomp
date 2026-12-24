#ifndef GAME_POEM_H
#define GAME_POEM_H

#include "game/vec.h"

#include "game/layout.h"

typedef struct Poem {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    char state[0x10];
    int fC0;
    char padC4[0x9];
    unsigned char fCD;
    char padCE[0x2];
    void * file;
    char padD4[0x3C];
    char voicePlayer[0x30];
    int phase;
    int kind;
    char pad148[0x10];
    int step;
    int count;
    int voice;
    int delay;
    char pad168[0x4];
} Poem;

#endif
