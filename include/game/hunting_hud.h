#ifndef GAME_HUNTING_HUD_H
#define GAME_HUNTING_HUD_H

#include "game/vec.h"

typedef struct HuntingHud {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    int flags;
    char pad4C[0x164];
} HuntingHud;

#endif
