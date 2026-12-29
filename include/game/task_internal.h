#ifndef GAME_TASK_INTERNAL_H
#define GAME_TASK_INTERNAL_H

#include "game/bool.h"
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

// Task as a class: the vtable pointer follows the data.
struct TaskObject {
    char data[0x44];
    virtual ~TaskObject();
    virtual void Update();
    virtual void Draw();
    virtual void OnEvent(int event);
    virtual void SendEvent(int event);

    static inline void operator delete(void *task) { Mem_Free(task); }
};

#endif
