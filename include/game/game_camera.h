#ifndef GAME_GAME_CAMERA_H
#define GAME_GAME_CAMERA_H

#include "game/vec.h"

#include "game/camera.h"

enum {
    CAMERA_APPROACHING = 0x10,
    CAMERA_DIRTY = 0x20,
    CAMERA_RESTART_SMOOTH_YAW = 0x40,
    CAMERA_SNAP_BEHIND_ACTOR = 0x80
};

typedef struct GameCamera {
    char pad0[0x44];
    void *vtable;
    unsigned int flags;
    char pad4C[0x4];
    Camera camera;
    int mode;
    int prevMode;
    char pad328[0x8];
    Vec3WA target;
    Vec3WA eye;
    Vec3WA up;
    Vec3WA pathTargetOffset;
    Vec3WA pathEyeBase;
    Vec3WA angles;
    float distance;
    float smoothDistance;
    float eyeHeight;
    float targetHeight;
    float goalYaw;
    float followRate;
    float yawMin;
    float yawMax;
    float smoothYaw;
    float smoothYawGoal;
    int smoothFrame;
    int actorKind;
    Vec3W eyeOffset;
    int pathId;
    int approachFrames;
    int modeFrames;
    int battleMode;
    int prevBattleMode;
    float aroundAngle;
    int viewMode;
    unsigned char viewSide;
    char pad3ED[0x3];
    int viewKind;
    int shotId;
    char pad3F8[0x8];
    Vec3W shotForward;
    int shotFrame;
    char pad414[0xC];
    Vec3WA shotEye;
    Vec3WA shotTarget;
    int shotPriority;
    int lastRandomShot;
    int blendShots[8];
    float blendRates[8];
    char pad488[0x8];
    Vec3WA moveFromEye;
    Vec3WA moveFromTarget;
    Vec3WA moveToEye;
    Vec3WA moveToTarget;
    int moveFrame;
    int moveFrames;
    int moveEase;
    unsigned char moveDone;
    char pad4DD[0x3];
    Vec3WA shakeEye;
    Vec3WA shakeTarget;
    int shakeFrame;
    int shakeFrames;
    float shakeX;
    float shakeY;
    int shakeMode;
    float f514;
    float f518;
    float f51C;
    float f520;
    unsigned char shakeForever;
    char pad525[0x3];
    int orbitXFrames;
    int orbitYFrames;
    float orbitXStep;
    float orbitYStep;
    int dollyFrames;
    float dollyStep;
    float roll;
    float rollStep;
    int rollFrames;
    float fov;
    float fovStep;
    int fovFrames;
    float camAnimTime;
    int camAnim;
    unsigned char camAnimPaused;
    unsigned char camAnimLoop;
    char pad562[0xE];
    Vec3W moveTarget;
    float moveYaw;
    float moveScale;
    char pad588[0x8];
} GameCamera;

#endif
