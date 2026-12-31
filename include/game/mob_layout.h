#ifndef GAME_MOB_LAYOUT_H
#define GAME_MOB_LAYOUT_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct MobLayout {
    int flags;
    int speed;
    REF(void) f8;
    REF(void) owner;
    char pad10[0x4];
    REF(void) vars;
    char pad18[0x4];
    REF(void) f1C;
    char pad20[0x30];
    REF(void) keys;
    char pad54[0x10];
    REF(void) partNames;
    char pad68[0x1C];
    int count;
    REF(struct MobPart) parts;
    char pad8C[0x4];
    Mat4 matrix;
    int layer;
    REF(void) parentScript;
    char padD8[0x8];
} MobLayout;

#endif
