#ifndef GAME_ADVICE_H
#define GAME_ADVICE_H

#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/state_prop.h"

typedef struct AdviceParams {
    ByteFlag finished;
} AdviceParams;

typedef struct Advice {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    void * mob;
    char pad4C[0x4];
    Layout layout;
    StateProp state;
    AdviceParams params;
    char padC5[0xB];
} Advice;

#endif
