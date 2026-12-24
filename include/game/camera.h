#ifndef GAME_CAMERA_H
#define GAME_CAMERA_H

#include "game/vec.h"

typedef struct Camera {
    unsigned int dirty;
    int left;
    int top;
    int width;
    int height;
    float fov;
    float zNear;
    float zFar;
    Vec3W eye;
    Vec3W target;
    Vec3W up;
    float roll;
    char pad54[0xC];
    float projection[16];
    float view[16];
    Mat4 inverseRotation;
    Mat4 listenerMatrix;
    Vec4 frustumCorners[8];
    Vec4 frustumPlanes[6];
    char pad240[0x20];
    float viewportX;
    float viewportY;
    float viewportWidth;
    float viewportHeight;
    float offsetX;
    float offsetY;
    char pad278[0x8];
    float originWidth;
    float originHeight;
    char pad288[0x8];
    char f290[16];
    char f2A0[16];
    float f2B0;
    float f2B4;
    char pad2B8[0x8];
    float f2C0;
    float f2C4;
    float f2C8;
    char pad2CC[0x4];
} Camera;

#endif
