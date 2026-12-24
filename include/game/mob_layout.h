#ifndef GAME_MOB_LAYOUT_H
#define GAME_MOB_LAYOUT_H

#include "game/vec.h"

typedef struct MobLayout {
    int flags;
    int speed;
    void *f8;
    void *owner;
    char pad10[0x4];
    void *vars;
    char pad18[0x4];
    void * f1C;
    char pad20[0x10];
    int f30;
    char pad34[0x1C];
    void * keys;
    char pad54[0x10];
    void *partNames;
    char pad68[0x1C];
    int count;
    void *parts;
    char pad8C[0x4];
    Mat4 matrix;
    int layer;
    void * parentScript;
    char padD8[0x8];
} MobLayout;

#endif
