#ifndef GAME_SCRIPT_STATE_H
#define GAME_SCRIPT_STATE_H

#include "game/vec.h"

typedef struct ScriptFile {
    int code;
    int strs;
} ScriptFile;

typedef struct Script {
    int state;
    int stackSize;
    int *pc;
    char *strs;
    int f10;
    int f14;
    int f18;
    char pad1C[0x44 - 0x1C];
    char *base;
    int f48;
    int f4C;
    int regs[10];
    int childCount;
    struct Script *children;
    ScriptFile *file;
    int f84;
    int f88;
    char pad8C[0x4];
    Mat4 mtx;
    int fD0;
    void *owner;
    int fD8;
    int fDC;
} Script;

#endif
