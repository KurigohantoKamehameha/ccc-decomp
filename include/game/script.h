#ifndef GAME_SCRIPT_H
#define GAME_SCRIPT_H

#include "game/types.h"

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
    int f78;
    int f7C;
    ScriptFile *file;
    int f84;
    int f88;
    char pad8C[0x4];
    Mat4 mtx;
    int fD0;
    void *owner;
} Script;

#define SCRIPT_SUBOP(s) ((*(s)->pc >> 8) & 0xFF)

Script *Script_Init(Script *s);
int Script_LoadFile(Script *s, const char *path);
int Script_Arg(Script *s, int v);

#endif
