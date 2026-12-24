#ifndef GAME_SCRIPT_STATE_H
#define GAME_SCRIPT_STATE_H

typedef struct Script Script;

struct Script {
    unsigned int flags;
    int speed;
    union {
        int *pc;
        char *str;
    };
    int *exitCode;
    int *f10;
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
    void *tasks;
    char pad8C[0x4];
    float mtx[16];
    int layer;
    Script *owner;
    char padD8[0x8];
};

#endif
