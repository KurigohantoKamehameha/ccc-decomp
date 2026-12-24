#ifndef GAME_DUNGEON_DAMAGE_H
#define GAME_DUNGEON_DAMAGE_H

#include "game/vec.h"

typedef struct DungeonDamageSlot {
    struct Mob *mob;
    int flags;
    int amount;
    int color;
    int delay;
    char pad14[0xC];
    float x;
    float y;
    char pad28[0x8];
} DungeonDamageSlot;

typedef struct DungeonDamage {
    char pad0[0x44];
    void *vtable;
    char pad48[0x8];
    DungeonDamageSlot slots[5];
} DungeonDamage;

#endif
