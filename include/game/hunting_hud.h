#ifndef GAME_HUNTING_HUD_H
#define GAME_HUNTING_HUD_H

#include "game/ref.h"
#include "game/vec.h"

enum HuntingHudFlag {
    HUNTING_HUD_SHOWN = 0x2,
    HUNTING_HUD_SUSPENDED = 0x4
};

typedef struct HuntingHud {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    int flags;
    char pad4C[0x164];
} HuntingHud;

#endif
