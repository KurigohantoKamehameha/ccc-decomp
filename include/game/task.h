#ifndef GAME_TASK_H
#define GAME_TASK_H

#include "game/types.h"

#ifdef __cplusplus
struct Task {
    char pad0[0x44];
    virtual ~Task();
    virtual void Update();
    virtual void Draw();
};
#define TASK_BEGIN(name) struct name : Task {
#else
typedef struct Task {
    char pad0[0x44];
    void *vt;
} Task;
#define TASK_BEGIN(name) struct name { Task task;
#endif

#endif
