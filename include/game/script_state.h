#ifndef GAME_SCRIPT_STATE_H
#define GAME_SCRIPT_STATE_H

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
        int *pc;
        char *str;
    };
    int *exitCode;
    int *drawCode;
    int *frameCode;
    int depth;
    int *stack[10];
    char *base;
    int varCount;
    int *vars;
    int regs[6];
    int wait;
    int timer;
    int res;
    int res2;
    int subCount;
    Script *subs;
    void *file;
    int taskCount;
    RenderTask *tasks;
    char pad8C[0x4];
    float mtx[16];
    int layer;
    Script *owner;
    char padD8[0x8];
};

#endif
