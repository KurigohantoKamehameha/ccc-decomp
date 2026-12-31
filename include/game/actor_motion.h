#ifndef GAME_ACTOR_MOTION_H
#define GAME_ACTOR_MOTION_H

#include "game/ref.h"
#include "game/vec.h"

// MotionAxis::ease
enum TurnEase {
    TURN_EASE_LINEAR,
    TURN_EASE_OUT,
    TURN_EASE_IN
};

// MotionAxis::yawDir and pitchDir
enum TurnDir {
    TURN_DIR_NONE = -1,
    TURN_DIR_POSITIVE = 0,
    TURN_DIR_NEGATIVE = 1
};

typedef struct Mat4Rows {
    Vec4A x, y, z, w;
} Mat4Rows;

typedef struct MotionAxis {
    float origin, current, f8, goal;
    int duration, elapsed;
    float start, target, base;
    int ease, yawDir, pitchDir;
} MotionAxis;

// ActorMotion::state
enum LookAtState {
    LOOK_AT_NONE = -1,
    LOOK_AT_AUTO = 0,
    LOOK_AT_POINT = 1,
    LOOK_AT_ACTOR = 2,
    LOOK_AT_ANGLES = 3
};

// ActorMotion::flags
enum LookAtFlag {
    LOOK_AT_PITCH_OFF = 0x1,
    LOOK_AT_YAW_OFF = 0x2,
    LOOK_AT_HOLD = 0x4,
    LOOK_AT_TURNING = 0x8,
    LOOK_AT_BODY_OFF = 0x20,
    LOOK_AT_BONE_MATRIX = 0x40
};

// ActorMotion::pendingFlags
enum LookAtPending {
    LOOK_AT_PENDING_SYNC = 0x10
};

// The bones that turn towards the target
enum LookAtBone {
    LOOK_AT_BONE_BODY = 2,
    LOOK_AT_BONE_HEAD = 4
};

// Angles are in degrees. headAngles is the pose of the current motion, before the head is turned.
typedef struct ActorMotion {
    REF(void) vtable;
    REF(struct Model) model;
    REF(struct Actor) actor;
    MotionAxis pitch, yaw, body;
    char pad9C[4];
    Vec4 ownerPos, ownerRot, fC0;
    Mat4 headBone, bodyBone, bone3;
    Mat4Rows headMatrix;
    Vec4 headAngles, position, rotation, targetPoint, targetAngles;
    int state, savedState, targetId, bodyTurned;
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
