#ifndef GAME_ACTOR_MOTION_H
#define GAME_ACTOR_MOTION_H

#include "game/vec.h"

typedef struct MotionAxis {
    float origin, current, f8, goal;
    int duration, elapsed;
    float start, target, base;
    int mode, yawDir, pitchDir;
} MotionAxis;

typedef struct ActorMotion {
    void *vtable;
    int model, actor;
    MotionAxis x, y, z;
    char pad9C[4];
    Vec4 ownerPos, ownerRot, fC0;
    Mat4 fD0, f110, f150, f190;
    Vec4 offset, position, rotation, targetPoint, target;
    int state, savedState, mode, f22C;
    float rangeSq, savedRangeSq;
    unsigned int flags;
    unsigned char f23C, f23D, disabled, savedDisabled, held, active, suspended;
    char pad243[0xD];
    float f250, f254, f258, f25C, f260;
    char f264[0x14];
    int f278, f27C, pendingFlags;
    int f284[2];
} ActorMotion;

#endif
