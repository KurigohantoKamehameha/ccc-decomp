#ifndef GAME_RENDER_TASK_H
#define GAME_RENDER_TASK_H

#include "game/ref.h"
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
    RENDER_TASK_NO_IMAGE = 4,
    RENDER_TASK_USES_CAMERA = 0x20,
    RENDER_TASK_NO_LAYOUT_MATRIX = 0x40,
    RENDER_TASK_KEY_APPLIED = 0x100,
    RENDER_TASK_ALWAYS_KEYED = 0x200,
    RENDER_TASK_LINKED_FRAME = 0x400,
    RENDER_TASK_MOVES_MOB_PARTS = 0x800,
    RENDER_TASK_HAS_OFFSET = 0x2000
};

// Lower half of RenderTask.type, the index into g_RenderTaskDrawers.
enum RenderTaskType {
    RENDER_TASK_TEXT,
    RENDER_TASK_TEXT_TWO_COLOR,
    RENDER_TASK_IMAGE,
    RENDER_TASK_CIRCLE,
    RENDER_TASK_CIRCLE_GRADIENT,
    RENDER_TASK_RING,
    RENDER_TASK_RING_GRADIENT,
    RENDER_TASK_SCISSOR,
    RENDER_TASK_LAYOUT,
    RENDER_TASK_DIALOG_TEXT,
    RENDER_TASK_MOB,
    RENDER_TASK_MOB_UNUSED1 = 18,
    RENDER_TASK_MOB_UNUSED2 = 21,
    RENDER_TASK_SCREEN_FRAME,
    RENDER_TASK_NAME_ICON = 25,
    RENDER_TASK_NAME_TEXT,
    RENDER_TASK_HIDDEN_TEXT,
    RENDER_TASK_PORTRAIT,
    RENDER_TASK_DIALOG_MOB
};

// Each track runs the movements whose bit (1 << movement) is set in its flags.
enum TaskTrackFlag {
    TASK_TRACK_USED = 1 << 31
};

enum TaskMove {
    TASK_MOVE_LINEAR,
    TASK_MOVE_EASE_IN,
    TASK_MOVE_EASE_OUT,
    TASK_MOVE_LOOP,
    TASK_MOVE_SLIDE = 5,
    TASK_MOVE_ALL = 0x3F
};

enum TaskScale {
    TASK_SCALE_LINEAR,
    TASK_SCALE_EASE_IN,
    TASK_SCALE_EASE_OUT,
    TASK_SCALE_ALL = 7
};

enum TaskRotate {
    TASK_ROTATE_SPIN,
    TASK_ROTATE_LINEAR,
    TASK_ROTATE_EASE_IN,
    TASK_ROTATE_EASE_OUT,
    TASK_ROTATE_ALL = 0xF
};

enum TaskWaveKind {
    TASK_WAVE_POSITION,
    TASK_WAVE_SCALE,
    TASK_WAVE_ROTATION,
    TASK_WAVE_ALL = 7
};

enum TaskColorKind {
    TASK_COLOR_FADE,
    TASK_COLOR_BLINK_TO_END,
    TASK_COLOR_BLINK_TO_START,
    TASK_COLOR_FADE_THEN_CLEAR,
    TASK_COLOR_ALL = 0xF
};

typedef struct RenderTask {
    unsigned int flags;
    int frame;
    int blend;
    int flip;
    int priority;
    int parent;
    int f18;
    REF(void) data;
    int type;
    REF(void) param;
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
