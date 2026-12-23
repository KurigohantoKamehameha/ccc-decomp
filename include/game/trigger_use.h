#ifndef GAME_TRIGGER_USE_H
#define GAME_TRIGGER_USE_H

#include "game/vec.h"

typedef struct TriggerUse {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    void *mob;
    int state;
    int step;
} TriggerUse;

#endif
