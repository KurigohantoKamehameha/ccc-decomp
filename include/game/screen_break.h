#ifndef GAME_SCREEN_BREAK_H
#define GAME_SCREEN_BREAK_H

#include "game/ref.h"
#include "game/gfx_vertex.h"

enum ScreenBreakFlag {
    SCREEN_BREAK_ACTIVE = 1,
    SCREEN_BREAK_READY = 2,
    SCREEN_BREAK_MOVING = 4,
    SCREEN_BREAK_FADING = 8,
    SCREEN_BREAK_DONE = 0x10
};

enum ScreenBreakKind {
    SCREEN_BREAK_QUADS,
    SCREEN_BREAK_SHARDS
};

typedef struct ScreenBreakShard {
    TexColorVertex v[8];
} ScreenBreakShard;

typedef struct ScreenBreakQuad {
    TexColorVertex v[4];
} ScreenBreakQuad;

typedef struct ScreenBreakWork {
    ScreenBreakShard shards[105];
    ScreenBreakQuad quads[126];
    Mat44A matrices[126];
    Vec3 position[126];
    Vec3 velocity[126];
    Vec3 rotation[126];
    Vec3 spin[126];
    Vec3 scale[126];
    unsigned char alpha[126];
    unsigned char red[126];
    unsigned char green[126];
    unsigned char blue[126];
    unsigned char delay[126];
} ScreenBreakWork;

typedef struct ScreenBreak {
    REF(ScreenBreakWork) work;
    signed char flags;
    char pad5[0x3];
    REF(void) texture;
    unsigned char duration;
    unsigned char holdFrames;
    unsigned char frame;
    unsigned char kind;
    unsigned char totalFrames;
    unsigned char noiseAlpha;
} ScreenBreak;

#endif
