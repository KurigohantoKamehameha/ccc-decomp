#ifndef GAME_TRIGGER_GET_H
#define GAME_TRIGGER_GET_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct Mob Mob;

typedef struct TriggerGet {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    REF(Mob) mob;
    int state;
    int step;
} TriggerGet;

#endif
