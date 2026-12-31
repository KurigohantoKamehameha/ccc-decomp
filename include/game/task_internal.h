#ifndef GAME_TASK_INTERNAL_H
#define GAME_TASK_INTERNAL_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/dispatch.h"
#include "game/mem_funcs.h"
#include "game/stl.h"

typedef struct TaskFlag {
    unsigned char enabled;
    bool used;
} TaskFlag;

typedef struct TaskSlot {
    unsigned char active;
    unsigned char enabled;
    int priority;
} TaskSlot;

struct Task {
    int magic;
    List<REF(Task)> children;
    List<REF(Task)>::iterator iter1;
    List<REF(Task)>::iterator iter2;
    REF(Task) parent;
    TaskFlag flags[8];
    TaskSlot slots[2];
    unsigned char done;
    unsigned char updated;
    int owner;
    int f3C;
    int f40;
    REF(void) vt;
};

// Task as a class: the vtable pointer follows the data.
struct TaskObject {
    char data[0x44];
    VTABLE
    VIRTUAL_DTOR(TaskObject);
    VIRTUAL(2, void, Update, (), (void *), (self));
    VIRTUAL(3, void, Draw, (), (void *), (self));
    VIRTUAL(4, void, OnEvent, (int event), (void *, int), (self, event));
    VIRTUAL(5, void, SendEvent, (int event), (void *, int), (self, event));

#ifndef CCC_PORT
    static inline void operator delete(void *task) { Mem_Free(task); }
#endif
};

#endif
