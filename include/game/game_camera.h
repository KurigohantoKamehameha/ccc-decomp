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
    Vec3WA f360;
    Vec3WA f370;
    Vec3WA angles;
    float f390;
    float f394;
    float f398;
    float f39C;
    char pad3A0[0x8];
    float f3A8;
    float f3AC;
    float f3B0;
    float f3B4;
    int f3B8;
    int actorKind;
    Vec3W f3C0;
    int f3D0;
    int f3D4;
    int f3D8;
    int f3DC;
    int f3E0;
    float f3E4;
    int f3E8;
    unsigned char f3EC;
    char pad3ED[0x3];
    int f3F0;
    int f3F4;
    char pad3F8[0x8];
    Vec3W f400;
    int f410;
    char pad414[0x2C];
    int f440;
    int f444;
    int f448[8];
    float f468[8];
    char pad488[0x8];
    char f490[0x10];
    char f4A0[0x10];
    char f4B0[0x10];
    char f4C0[0x10];
    int f4D0;
    int f4D4;
    int f4D8;
    unsigned char f4DC;
    char pad4DD[0x3];
    Vec3WA f4E0;
    Vec3WA f4F0;
    int f500;
    int f504;
    float f508;
    float f50C;
    int f510;
    float f514;
    float f518;
    float f51C;
    float f520;
    unsigned char f524;
    char pad525[0x3];
    int f528;
    int f52C;
    float f530;
    float f534;
    int f538;
    float f53C;
    float f540;
    float f544;
    int f548;
    float f54C;
    float f550;
    int f554;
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
