#ifndef GAME_CHOICE_H
#define GAME_CHOICE_H

#include "game/ref.h"
#include "game/layout.h"

#include "game/vec.h"

typedef struct Mob Mob;

typedef struct Choice {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    REF(Mob) mob;
    char pad4C[0x4];
    Layout surface;
    int step;
    int flags;
    int row;
    int rowCount;
    char text[7][64];
    unsigned char disabled[7];
    char pad287[0x1];
} Choice;

#endif
