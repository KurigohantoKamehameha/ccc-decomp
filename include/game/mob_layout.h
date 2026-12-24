#ifndef GAME_MOB_LAYOUT_H
#define GAME_MOB_LAYOUT_H

#include "game/vec.h"

typedef struct MobLayout {
    int flags;
    int id;
    void *f8;
    void *owner;
    char pad10[0x4];
    void *vars;
    char pad18[0x4];
    void * f1C;
    char pad20[0x10];
    int f30;
    char pad34[0x1C];
    void * f50;
    char pad54[0x10];
    void *f64;
    char pad68[0x1C];
    int count;
    void *parts;
    char pad8C[0x4];
    Mat4 matrix;
    int layer;
    void * fD4;
    char padD8[0x8];
} MobLayout;

#endif
