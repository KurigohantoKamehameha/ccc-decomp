#ifndef GAME_PROGRESS_H
#define GAME_PROGRESS_H

#include "game/layout.h"
#include "game/state_prop.h"

typedef struct ProgressParams {
    unsigned char finished;
#ifdef __cplusplus
    ProgressParams() {}
    ProgressParams(const ProgressParams &o) { finished = o.finished; }
#endif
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
