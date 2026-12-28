#ifndef GAME_RENDER_TASK_H
#define GAME_RENDER_TASK_H

#include "game/mob.h"
#include "game/vec.h"

typedef struct TaskPosTrack {
    float current;
    float base;
    float from;
    float to;
    float offset;
    unsigned int flags;
    int time;
    int duration;
} TaskPosTrack;

typedef struct TaskTrack {
    float current;
    float base;
    float from;
    float to;
    unsigned int flags;
    int time;
    int duration;
} TaskTrack;

typedef struct TaskWave {
    float current;
    float angle;
    float speed;
    float amplitude;
    float damping;
    int flags;
} TaskWave;

typedef struct TaskColor {
    LayoutColor current;
    LayoutColor from;
    LayoutColor to;
    int flags;
    int time;
    int duration;
} TaskColor;

enum RenderTaskFlag {
    RENDER_TASK_SHOWN = 1,
    RENDER_TASK_MOVED = 2,
    RENDER_TASK_LINKED_FRAME = 0x400
};

typedef struct RenderTask {
    unsigned int flags;
    int frame;
    int blend;
    int flip;
    int priority;
    int parent;
    int f18;
    void *data;
    int type;
    void *param;
    int param2;
    int param3;
    int link;
    TaskPosTrack position[3];
    TaskTrack scale[3];
    TaskTrack rotation[3];
    TaskWave wave[3];
    TaskColor color;
    char pad19C[0x4];
    Mat4 matrix;
} RenderTask;

#endif
