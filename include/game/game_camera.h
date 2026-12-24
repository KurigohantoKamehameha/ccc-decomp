#ifndef GAME_GAME_CAMERA_H
#define GAME_GAME_CAMERA_H

#include "game/vec.h"

#include "game/camera.h"

typedef struct GameCamera {
    char pad0[0x44];
    void *vtable;
    unsigned int flags;
    char pad4C[0x4];
    Camera camera;
    int f320;
    int f324;
    char pad328[0x8];
    Vec3WA target;
    Vec3WA eye;
    Vec3WA up;
    char pad360[0x20];
    Vec3WA angles;
    float f390;
    float f394;
    float f398;
    float f39C;
    char pad3A0[0x8];
    float f3A8;
    float f3AC;
    char pad3B0[0x8];
    int f3B8;
    int actorKind;
    char pad3C0[0x14];
    int f3D4;
    char pad3D8[0x180];
    float camAnimTime;
    int camAnim;
    unsigned char camAnimPaused;
    unsigned char f561;
    char pad562[0xE];
    Vec3W moveTarget;
    float moveYaw;
    float moveScale;
    char pad588[0x8];
} GameCamera;

#endif
