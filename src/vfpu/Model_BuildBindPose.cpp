#include "game/protos.h"
#include "game/types.h"

struct MaterialUpdate {
    int id;
    char pad04[8];
    unsigned char alpha;
    char pad0D[3];
};

struct ModelTransform {
    unsigned flags;
    struct Skeleton *skeleton;
    char pad08[8];
    Vec4 position;
    Vec4 rotation;
    float scale;
    char pad34[0xC];
    Mat4 world;
    char pad80[0xB0];
    Mat4 *matrices;
    Mat4 *boneTransforms;
    char pad138[0xC];
    unsigned char alpha;
    char pad145[0xAF];
    struct MatrixPatch *patches;
    int patchCount;
    void *commands;
    unsigned commandBytes;
    char pad204[0xC];
    struct MaterialUpdate *updates;
    void *materialData;
    unsigned materialBytes;
};

static inline void TranslateMatrix(Mat4 *out, Mat4 *matrix, Vec4 *position)
{
    _asm {
        lv.q C000, 0(matrix)
        lv.q C010, 16(matrix)
        lv.q C020, 32(matrix)
        lv.q C030, 48(matrix)
    }
    _asm {
        lv.q C100, 0(position)
        vadd.t C100, C100, C030
        sv.q C000, 0(out)
        sv.q C010, 16(out)
        sv.q C020, 32(out)
        sv.q C100, 48(out)
    }
}

struct Bone {
    char pad00[0x20];
    Mat4 correction;
    Mat4 local;
    int parent;
    char padA4[8];
    Vec3 position;
    char padB8[8];
    Vec4 rotation;
    Vec3 scale;
    char padDC[4];
    short id;
    char padE2[0xE];
};

struct Skeleton {
    int count;
    Bone *bones;
    char pad08[8];
    int materialCount;
    int f14;
    int meshCount;
    struct Mesh *meshes;
    char pad20[0x18];
    Vec3 center;
    float radius;
    int f48;
    struct MatrixTable *matrixTable;
};

static inline void ApplyBoneTransform(Mat4 *matrix, const Mat4 *factor)
{
    _asm {
        lv.q C100, 0(matrix)
        lv.q C110, 16(matrix)
        lv.q C120, 32(matrix)
        lv.q C130, 48(matrix)
    }
    _asm {
        lv.q C200, 0(factor)
        lv.q C210, 16(factor)
        lv.q C220, 32(factor)
        lv.q C230, 48(factor)
        vmmul.q M000, M200, M100
        sv.q C000, 0(matrix)
        sv.q C010, 16(matrix)
        sv.q C020, 32(matrix)
        sv.q C030, 48(matrix)
    }
}

static inline void MultiplyAttachment(Mat4 *out, const Mat4 *local, const Mat4 *world)
{
    _asm {
        lv.q C100, 0(world)
        lv.q C110, 16(world)
        lv.q C120, 32(world)
        lv.q C130, 48(world)
    }
    _asm {
        lv.q C200, 0(local)
        lv.q C210, 16(local)
        lv.q C220, 32(local)
        lv.q C230, 48(local)
        vmmul.q E000, E200, E100
    }
    _asm {
        sv.q C000, 0(out)
        sv.q C010, 16(out)
        sv.q C020, 32(out)
        sv.q C030, 48(out)
    }
}

static inline void QuaternionMatrix(Mat4 *out, const Vec4 *rotation)
{
    _asm {
        lv.q C130, 0(rotation)
        vmov.q C100, C130[w,z,-y,-x]
        vmov.q C110, C130[-z,w,x,-y]
        vmov.q C120, C130[y,-x,w,-z]
        vmov.q C200, C130[w,z,-y,x]
        vmov.q C210, C130[-z,w,x,y]
        vmov.q C220, C130[y,-x,w,z]
        vmov.q C230, C130[-x,-y,-z,w]
        vmmul.q E000, E200, E100
        vidt.q R003
        vidt.q C030
        sv.q C000, 0(out)
        sv.q C010, 16(out)
        sv.q C020, 32(out)
        sv.q C030, 48(out)
    }
}

extern "C" void Mat4_SetScale(float *, float, float, float);
extern "C" void sceVfpuMemcpy(void *, const void *, int);
extern "C" void sceVfpuMatrix4Inverse2(Mat4 *, float *, Mat4 *);
extern "C" void *memcpy(void *, const void *, unsigned);

static inline void AccumulateBone(Mat4 *matrix, const Bone *bone, Mat4 *temp)
{
    memcpy(temp, &bone->local, sizeof(Mat4));
    ApplyBoneTransform(matrix, temp);
}

extern "C" void Model_BuildBindPose(ModelTransform *model)
{
    Mat4 rotation, scaling;
    float determinant;
    Bone *bone = model->skeleton->bones;
    for (int i = 0; i < model->skeleton->count; ++i, ++bone) {
        Vec4 quaternion __attribute__((aligned(16)));
        Vec4 position, scale;
        memcpy(&quaternion, &bone->rotation, sizeof(Vec4));
        memcpy(&position, &bone->position, sizeof(Vec3));
        memcpy(&scale, &bone->scale, sizeof(Vec3));
        position.w = 1.0f;
        scale.w = 1.0f;
        QuaternionMatrix(&rotation, &quaternion);
        Mat4_SetScale(scaling.m, scale.x, scale.y, scale.z);
        TranslateMatrix(&bone->local, &scaling, &position);
        MultiplyAttachment(&bone->local, &rotation, &bone->local);
    }

    determinant = 1.0f;
    for (int i = 0; i < model->skeleton->count; ++i) {
        Mat4 temp;
        bone = &model->skeleton->bones[i];
        Mat4 *matrix = &model->matrices[i];
        Vfpu_Mat4Identity(matrix);
        for (;;) {
            if (bone->parent == -1) {
                AccumulateBone(matrix, bone, &temp);
                break;
            }
            AccumulateBone(matrix, bone, &temp);
            bone = &model->skeleton->bones[bone->parent];
        }
        bone = &model->skeleton->bones[i];
        sceVfpuMatrix4Inverse2(&temp, &determinant, matrix);
        sceVfpuMemcpy(&model->boneTransforms[i], matrix, sizeof(Mat4));
        memcpy(&bone->correction, &temp, sizeof(Mat4));
        ApplyBoneTransform(matrix, &temp);
    }
}
