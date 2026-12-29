#ifndef GAME_TRIGGER_GET_H
#define GAME_TRIGGER_GET_H

#include "game/vec.h"

typedef struct Mob Mob;

typedef struct TriggerGet {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    Mob *mob;
    int state;
    int step;
} TriggerGet;

#endif
