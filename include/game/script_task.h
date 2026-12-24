#ifndef GAME_SCRIPT_TASK_H
#define GAME_SCRIPT_TASK_H

#include "game/vec.h"

typedef struct ScriptTask {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    int id;
    char pad4C[0x4];
    char script[68];
    int owner;
    int varCount;
    void * vars;
    char padA0[0x28];
    int scriptCount;
    void *scripts;
    char padD0[0x4];
    int taskCount;
    void *tasks;
    char padDC[0x54];
    char link[1];
    char pad131[0x7];
    void * linkTask;
    char pad13C[0x4];
} ScriptTask;

#endif
