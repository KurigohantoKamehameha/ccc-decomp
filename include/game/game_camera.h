#ifndef GAME_GAME_CAMERA_H
#define GAME_GAME_CAMERA_H

#include "game/ref.h"
#include "game/vec.h"

#include "game/camera.h"

enum CameraFlag {
    CAMERA_JUMP = 2,
    CAMERA_TURNING_BEHIND_ACTOR = 4,
    CAMERA_EASING_DISTANCE = 8,
    CAMERA_APPROACHING = 0x10,
    CAMERA_DIRTY = 0x20,
    CAMERA_RESTART_SMOOTH_YAW = 0x40,
    CAMERA_SNAP_BEHIND_ACTOR = 0x80,
    CAMERA_MODE_JUST_SET = 0x100,
    CAMERA_TURNED_BY_PLAYER = 0x200
};

enum CameraMode {
    CAMERA_MODE_NONE,
    CAMERA_MODE_FOLLOW,
    CAMERA_MODE_BATTLE,
    CAMERA_MODE_FIXED,
    CAMERA_MODE_MOVE,
    CAMERA_MODE_STILL,
    CAMERA_MODE_PATH,
    CAMERA_MODE_SHOT,
    CAMERA_MODE_ORBIT,
    CAMERA_MODE_PATH_OFFSET,
    CAMERA_MODE_VIEWPORT,
    CAMERA_MODE_KEY_MOVE,
    CAMERA_MODE_ANIM,
    CAMERA_MODE_FOLLOW_ON_PATH,
    CAMERA_MODE_BATTLE_KEY,
    CAMERA_MODE_FOLLOW_NO_TURNING
};

// How the battle camera gets to its view; reset and jump go on as smooth.
enum CameraBattleMode {
    CAMERA_BATTLE_RESET,
    CAMERA_BATTLE_HELD,
    CAMERA_BATTLE_JUMP,
    CAMERA_BATTLE_SMOOTH,
    CAMERA_BATTLE_DIRECT
};

enum CameraViewKind {
    CAMERA_VIEW_NORMAL,
    CAMERA_VIEW_EVEN,
    CAMERA_VIEW_FINISH
};

enum CameraEase {
    CAMERA_EASE_LINEAR,
    CAMERA_EASE_OUT,
    CAMERA_EASE_IN
};

enum CameraShake {
    CAMERA_SHAKE_RANDOM,
    CAMERA_SHAKE_FADE_OUT,
    CAMERA_SHAKE_FADE_IN,
    CAMERA_SHAKE_DAMPED,
    CAMERA_SHAKE_RANDOM_NO_RETURN
};

// BattleCameraShot.kind: what happens to the camera after the first frame of a shot.
enum CameraShotKind {
    CAMERA_SHOT_STILL,
    CAMERA_SHOT_FOLLOW,
    CAMERA_SHOT_LOOK_AFTER,
    CAMERA_SHOT_BLEND_THEN_STILL,
    CAMERA_SHOT_FOLLOW_FOR_FRAMES
};

// What GameCamera_GetUnitPoint finds; 4 to 10 are the bones 0xCD to 0xD3.
enum CameraUnitPoint {
    CAMERA_POINT_POSITION,
    CAMERA_POINT_HEAD,
    CAMERA_POINT_ROOT_BONE,
    CAMERA_POINT_BATTLE_AXIS,
    CAMERA_POINT_BONE_CD,
    CAMERA_POINT_BONE_CE,
    CAMERA_POINT_BONE_CF,
    CAMERA_POINT_BONE_D0,
    CAMERA_POINT_BONE_D1,
    CAMERA_POINT_BONE_D2,
    CAMERA_POINT_BONE_D3,
    CAMERA_POINT_HEAD_NO_DEPTH
};

typedef struct GameCamera {
    char pad0[0x44];
    REF(void) vtable;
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
