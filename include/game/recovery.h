#ifndef GAME_RECOVERY_H
#define GAME_RECOVERY_H
#include "game/actor.h"

enum RecoveryMode {
    RECOVERY_HP,
    RECOVERY_HP_PERCENT,
    RECOVERY_MP,
    RECOVERY_MP_PERCENT,
    RECOVERY_BOTH,
    RECOVERY_BOTH_PERCENT,
    RECOVERY_HP_PERCENT_2 = 7,
    RECOVERY_BOTH_PERCENT_2
};

typedef struct Recovery {
    char pad00[0x14];
    int first;
    int second;
} Recovery;
#endif
