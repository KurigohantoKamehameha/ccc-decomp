#ifndef GAME_BONE_MODEL_H
#define GAME_BONE_MODEL_H

#include "game/types.h"

struct Actor;

typedef struct BoneModel {
    char pad00[0xEC];
    int bone;
    struct Actor *actor;
    char padF4[0x6C];
    int f160;
} BoneModel;

typedef struct BoneRotation {
    float x, y, z;
    char padC[4];
} BoneRotation;

typedef union BoneTransform {
    Mat4 matrix;
    struct {
        Vec4 basis[3];
        Vec4 position;
    } parts;
} BoneTransform;

extern void EffectBone_GetMatrix(Mat4 *, BoneModel *);

#endif
