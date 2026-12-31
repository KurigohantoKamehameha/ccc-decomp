#ifndef GAME_SCRIPT_STATE_H
#define GAME_SCRIPT_STATE_H

#include "game/ref.h"

typedef struct RenderTask RenderTask;
typedef struct Script Script;

enum ScriptFlag {
    SCRIPT_FINISHED = 1,
    SCRIPT_KEEP_FILE = 2,
    SCRIPT_HAS_MATRIX = 4,
    SCRIPT_PAUSED = 8,
    SCRIPT_KEEP_TASKS = 0x20,
    SCRIPT_KEEP_VARS = 0x40,
    SCRIPT_STOP_ON_EVENT = 0x80
};

enum ScriptOperandKind {
    SCRIPT_OPERAND_INT,
    SCRIPT_OPERAND_FLOAT,
    SCRIPT_OPERAND_MEMORY,
    SCRIPT_OPERAND_VARIABLE
};

struct Script {
    unsigned int flags;
    int speed;
    union {
        REF(int) pc;
        REF(char) str;
    };
    REF(int) exitCode;
    REF(int) drawCode;
    REF(int) frameCode;
    int depth;
    REF(int) stack[10];
    REF(char) base;
    int varCount;
    REF(int) vars;
    int regs[6];
    int wait;
    int timer;
    int res;
    int res2;
    int subCount;
    REF(Script) subs;
    REF(void) file;
    int taskCount;
    REF(RenderTask) tasks;
    char pad8C[0x4];
    float mtx[16];
    int layer;
    REF(Script) owner;
    char padD8[0x8];
};

#endif
