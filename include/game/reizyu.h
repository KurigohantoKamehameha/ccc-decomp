#ifndef GAME_REIZYU_H
#define GAME_REIZYU_H

#include "game/ref.h"
#include "game/layout.h"

typedef struct Reizyu {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
} Reizyu;

typedef struct ReizyuLeo {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
} ReizyuLeo;

#endif
