#ifndef GAME_TASK_H
#define GAME_TASK_H

#include "game/dispatch.h"
#include "game/types.h"

#ifdef __cplusplus
struct Task {
    char pad0[0x44];
    VTABLE
    VIRTUAL_DTOR(Task);
    VIRTUAL(2, void, Update, (), (void *), (self));
    VIRTUAL(3, void, Draw, (), (void *), (self));
};
#define TASK_BEGIN(name) struct name : Task {
#else
typedef struct Task {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    char pad14[0x30];
    void *vt;
} Task;
#define TASK_BEGIN(name) struct name { Task task;
#endif

#endif
