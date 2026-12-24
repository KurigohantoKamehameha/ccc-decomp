#ifndef GAME_STAFF_ROLL_H
#define GAME_STAFF_ROLL_H

#include "game/layout.h"
#include "game/state_prop.h"

typedef struct StaffRollParams {
    unsigned char f0;
    unsigned char f1;
#ifdef __cplusplus
    StaffRollParams() {}
    StaffRollParams(const StaffRollParams &o) { f0 = o.f0; f1 = o.f1; }
#endif
} StaffRollParams;

typedef struct StaffRoll {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    Layout layoutB0;
    StateProp state;
    StaffRollParams params;
    char pad126[0x2];
    int page;
    int frame;
    void * effects[7];
    int effectCount;
} StaffRoll;

#endif
