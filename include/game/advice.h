#ifndef GAME_ADVICE_H
#define GAME_ADVICE_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/state_prop.h"

typedef struct Mob Mob;

typedef struct AdviceParams {
    ByteFlag finished;
#if defined(__cplusplus) && (defined(__GNUC__) || !defined(__SNC__))
    bool operator==(const AdviceParams &o) const { return finished == o.finished; }
    bool operator!=(const AdviceParams &o) const { return !(*this == o); }
#endif
} AdviceParams;

typedef struct Advice {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    REF(Mob) mob;
    char pad4C[0x4];
    Layout layout;
    ScreenState state;
    AdviceParams params;
    char padC5[0xB];
} Advice;

#endif
