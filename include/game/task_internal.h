#ifndef GAME_TASK_INTERNAL_H
#define GAME_TASK_INTERNAL_H

#include "game/stl.h"

typedef struct TaskFlag {
    unsigned char enabled;
    unsigned char used;
} TaskFlag;

typedef struct TaskSlot {
    unsigned char active;
    unsigned char enabled;
    int priority;
} TaskSlot;

struct Task {
    int magic;
    List<Task *> children;
    List<Task *>::iterator iter1;
    List<Task *>::iterator iter2;
    Task *parent;
    TaskFlag flags[8];
    TaskSlot slots[2];
    unsigned char done;
    unsigned char updated;
    int owner;
    int f3C;
    int f40;
    void *vt;
};

#endif
