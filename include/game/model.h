#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include "game/byte_order.h"
#include "game/ref.h"
#include "game/vec.h"

// With either ONE_LIST flag the whole model is one draw list with one matrix.
enum ModelFlag {
    MODEL_KEEPS_OLD_MOTION = 1,
    MODEL_OWN_TEXTURES = 2,
    MODEL_FOG = 4,
    MODEL_ONE_LIST_CHARA = 8,
    MODEL_ONE_LIST_FIELD = 0x10,
    MODEL_ONE_LIST = 0x18,
    MODEL_HAS_DRAW_LISTS = 0x20,
    MODEL_ALPHA_SET = 0x40,
    MODEL_COLOR_SET = 0x80,
    MODEL_TEXTURES_ONLY = 0x100,
    MODEL_BONE_TWEENS = 0x200,
    MODEL_MATERIAL_TWEENS = 0x400,
    MODEL_NO_PACK_MATERIALS = 0x800,
    MODEL_TEXTURES_CHANGE = 0x1000,
    MODEL_CLAMP_TEXTURES = 0x2000,
    MODEL_AT_HEAP_END = 0x4000,
    MODEL_CLIP = 0x8000,
    MODEL_OWN_FOG = 0x10000
};

typedef struct Model {
    unsigned int flags;
    REF(void) data;
    unsigned char tagged8;
    unsigned char f9;
    char padA[0x6];
    Vec3WA position;
    Vec3WA rotation;
    float scale;
    char pad34[0xC];
    Mat4 matrix;
    REF(struct Motion) motion;
    REF(void) nextMotion;
    int motionCount;
    REF(void) motions[32];
    float frame;
    float speed;
    float rangeStart;
    float rangeEnd;
    float speedScale;
    float blend;
    float blendStep;
    float blendTime;
    float nextFrame;
    REF(Mat4) skinMatrices;
    REF(Mat4) boneMatrices;
    REF(struct Model) baseModel;
    unsigned char useBoneOffsets;
    char pad13D[0x3];
    REF(void) textures;
    unsigned char alpha;
    unsigned char loop;
    char pad146[0x2];
    REF(void) uvAnim;
    float uvTime;
    float uvSpeed;
    float uvSpeedScale;
    char pad158[0x48];
    REF(void) colorAnim;
    float colorTime;
    float colorSpeed;
    float colorSpeedScale;
    REF(void) materialAnim;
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
        COLOR_BYTES(colorBytes);
    };
    REF(void) rotations;
    int f1E8;
    REF(void) shapeMotion;
    REF(void) boneListener;
    REF(void) bones;
    int boneCount;
    REF(void) boneBuffer;
    int boneBufferSize;
    REF(void) parts;
    REF(void) partBuffer;
    int partBufferSize;
    REF(void) materials;
    REF(void) materialBuffer;
    int materialBufferSize;
    float fogNear;
    float fogFar;
    int fogColor;
    unsigned char useTaggedHeap;
    char pad229[0x7];
} Model;

#endif
