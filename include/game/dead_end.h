#ifndef GAME_DEAD_END_H
#define GAME_DEAD_END_H

#include "game/panel_surface.h"
#include "game/state_prop.h"

typedef struct DeadEndParams {
    unsigned char busy;
    unsigned char finished;
#ifdef __cplusplus
    DeadEndParams() {}
    DeadEndParams(const DeadEndParams &o) { busy = o.busy; finished = o.finished; }
#endif
} DeadEndParams;

typedef struct DeadEnd {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Surface image;
    StateProp state;
    DeadEndParams params;
    char padB6[0x2];
    int alpha;
    int fadeFrames;
    int kind;
    char padC4[0xC];
} DeadEnd;

#endif
