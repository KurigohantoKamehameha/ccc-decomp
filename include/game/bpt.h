#ifndef GAME_BPT_H
#define GAME_BPT_H

#include "game/ref.h"


typedef struct Bpt {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    int state;
    int tileCount;
    int alpha;
    int fadeFrame;
    int icon;
    REF(void) text;
} Bpt;

#endif
