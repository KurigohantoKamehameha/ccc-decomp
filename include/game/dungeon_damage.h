#ifndef GAME_DUNGEON_DAMAGE_H
#define GAME_DUNGEON_DAMAGE_H

#include "game/vec.h"

typedef struct DungeonDamageSlot {
    int state;
    char pad4[0x2C];
} DungeonDamageSlot;

typedef struct DungeonDamage {
    char pad0[0x44];
    void *vtable;
    char pad48[0x8];
    DungeonDamageSlot slots[5];
} DungeonDamage;

#endif
