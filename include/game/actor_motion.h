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
    Mat4 headBone, bone2, bone3, headMatrix;
    Vec4 offset, position, rotation, targetPoint, target;
    int state, savedState, mode, bodyTurned;
    float rangeSq, savedRangeSq;
    unsigned int flags;
    unsigned char ignoreRange, hasTarget, disabled, savedDisabled, held, active, suspended;
    char pad243[0xD];
    float f250, f254, f258, f25C, f260;
    char f264[0x14];
    int charaId, motionId, pendingFlags;
    int motionKeys[2];
} ActorMotion;

#endif
