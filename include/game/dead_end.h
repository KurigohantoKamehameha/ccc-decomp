#ifndef GAME_DEAD_END_H
#define GAME_DEAD_END_H

#include "game/panel_surface.h"
#include "game/state_prop.h"

typedef struct DeadEndParams {
    unsigned char f0;
    unsigned char f1;
#ifdef __cplusplus
    DeadEndParams() {}
    DeadEndParams(const DeadEndParams &o) { f0 = o.f0; f1 = o.f1; }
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
    int fB8;
    int fBC;
    int fC0;
    char padC4[0xC];
} DeadEnd;

#endif
