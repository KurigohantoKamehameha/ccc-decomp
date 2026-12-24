#ifndef GAME_RECOVERY_H
#define GAME_RECOVERY_H
#include "game/actor.h"

typedef struct Recovery {
    char pad00[0x14];
    int first;
    int second;
} Recovery;
#endif
