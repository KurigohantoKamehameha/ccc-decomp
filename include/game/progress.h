#ifndef GAME_PROGRESS_H
#define GAME_PROGRESS_H

#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/state_prop.h"

typedef struct ProgressParams {
    ByteFlag finished;
} ProgressParams;

typedef struct Progress {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    StateProp state;
    ProgressParams params;
    char padC5[0x3];
    int kind;
    char padCC[0x4];
} Progress;

#endif
