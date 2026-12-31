#ifndef GAME_DEAD_END_H
#define GAME_DEAD_END_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/byte_flag.h"
#include "game/panel_surface.h"
#include "game/state_prop.h"

typedef struct DeadEndParams {
    unsigned char busy;
    ByteFlag finished;
#if defined(__cplusplus) && (defined(__GNUC__) || !defined(__SNC__))
    bool operator==(const DeadEndParams &o) const { return finished == o.finished && busy == o.busy; }
    bool operator!=(const DeadEndParams &o) const { return !(*this == o); }
#endif
} DeadEndParams;

typedef struct DeadEnd {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Surface image;
    ScreenState state;
    DeadEndParams params;
    char padB6[0x2];
    int alpha;
    int fadeFrames;
    int kind;
    char padC4[0xC];
} DeadEnd;

#endif
