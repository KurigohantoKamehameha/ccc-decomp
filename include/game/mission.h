#ifndef GAME_MISSION_H
#define GAME_MISSION_H

#include "game/ref.h"
#include "game/layout.h"
#include "game/state_prop.h"

typedef struct Mission {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
    ScreenState state;
    char padC4[0x4];
    int kind;
    int fCC;
    unsigned char finished;
    char padD1[0xF];
} Mission;

#endif
