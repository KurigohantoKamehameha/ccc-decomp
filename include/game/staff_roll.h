#ifndef GAME_STAFF_ROLL_H
#define GAME_STAFF_ROLL_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/state_prop.h"

typedef struct StaffRollParams {
    unsigned char f0;
    ByteFlag finished;
#if defined(__cplusplus) && (defined(__GNUC__) || !defined(__SNC__))
    bool operator==(const StaffRollParams &o) const { return finished == o.finished && f0 == o.f0; }
    bool operator!=(const StaffRollParams &o) const { return !(*this == o); }
#endif
} StaffRollParams;

typedef struct StaffRoll {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
    Layout layoutB0;
    ScreenState state;
    StaffRollParams params;
    char pad126[0x2];
    int page;
    int frame;
    REF(void) effects[7];
    int effectCount;
} StaffRoll;

#endif
