#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include "game/vec.h"

typedef struct Model {
    unsigned int flags;
    void *data;
    unsigned char tagged8;
    unsigned char f9;
    char padA[0x6];
    Vec3WA position;
    Vec3WA rotation;
    float scale;
    char pad34[0xC];
    Mat4 matrix;
    void *motion;
    void *nextMotion;
    int motionCount;
    void *motions[32];
    float frame;
    float speed;
    float rangeStart;
    float rangeEnd;
    float speedScale;
    float blend;
    float blendStep;
    float blendTime;
    float nextFrame;
    Mat4 *skinMatrices;
    Mat4 *boneMatrices;
    struct Model *baseModel;
    unsigned char useBoneOffsets;
    char pad13D[0x3];
    void *textures;
    unsigned char alpha;
    unsigned char loop;
    char pad146[0x2];
    void *uvAnim;
    float uvTime;
    float uvSpeed;
    float uvSpeedScale;
    char pad158[0x48];
    void *colorAnim;
    float colorTime;
    float colorSpeed;
    float colorSpeedScale;
    void *materialAnim;
    float materialTime;
    float materialSpeed;
    float materialSpeedScale;
    unsigned char motionPaused;
    unsigned char uvPaused;
    unsigned char colorPaused;
    unsigned char materialPaused;
    int rootMode;
    char pad1C8[0x8];
    float rootScaleX;
    float rootScaleY;
    float rootScaleZ;
    char pad1DC[0x4];
    union {
        int color;
        unsigned char colorBytes[4];
    };
    void *rotations;
    int f1E8;
    void *shapeMotion;
    void *boneListener;
    void *bones;
    int boneCount;
    void *boneBuffer;
    int boneBufferSize;
    void *parts;
    void *partBuffer;
    int partBufferSize;
    void *materials;
    void *materialBuffer;
    int materialBufferSize;
    float fogNear;
    float fogFar;
    int fogColor;
    unsigned char useTaggedHeap;
    char pad229[0x7];
} Model;

#endif
