#ifndef GAME_DUNGEON_DAMAGE_H
#define GAME_DUNGEON_DAMAGE_H

#include "game/ref.h"
#include "game/vec.h"

enum DungeonDamageFlag {
    DAMAGE_SLOT_USED = 1,
    DAMAGE_SLOT_STARTED = 2,
    DAMAGE_SLOT_SECOND_DIGITS = 4
};

typedef struct DungeonDamageSlot {
    REF(struct Mob) mob;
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
    REF(void) vtable;
    char pad48[0x8];
    DungeonDamageSlot slots[5];
} DungeonDamage;

#endif
