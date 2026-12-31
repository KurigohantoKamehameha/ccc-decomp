#include "game/ref.h"
#include "game/addr.h"
#include "game/types.h"
#include "game/libc_funcs.h"
#include "game/vfpu_funcs.h"

struct MaterialUpdate {
    int id;
    char pad04[8];
    unsigned char alpha;
    char pad0D[3];
};

struct ModelTransform {
    unsigned flags;
    REF(struct Skeleton) skeleton;
    char pad08[8];
    Vec4 position;
    Vec4 rotation;
    float scale;
    char pad34[0xC];
    Mat4 world;
    char pad80[0xB0];
    REF(Mat4) matrices;
    REF(Mat4) boneTransforms;
    char pad138[0xC];
    unsigned char alpha;
    char pad145[0xAF];
    REF(struct MatrixPatch) patches;
    int patchCount;
    REF(void) commands;
    unsigned commandBytes;
    char pad204[0xC];
    REF(struct MaterialUpdate) updates;
    REF(void) materialData;
    unsigned materialBytes;
};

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
    REF(Bone) bones;
    char pad08[8];
    int materialCount;
    int f14;
    int meshCount;
    REF(struct Mesh) meshes;
    char pad20[0x18];
    Vec3 center;
    float radius;
    int f48;
    REF(struct MatrixTable) matrixTable;
};

static inline void ApplyBoneCorrection(Mat4 *matrix, const Bone *bone)
{
    _asm {
        lv.q C400, 0(matrix)
        lv.q C410, 16(matrix)
        lv.q C420, 32(matrix)
        lv.q C430, 48(matrix)
    }
    const Mat4 *factor = &bone->correction;
    _asm {
        lv.q C100, 0(factor)
        lv.q C110, 16(factor)
        lv.q C120, 32(factor)
        lv.q C130, 48(factor)
        vmmul.q M400, M400, M100
        sv.q C400, 0(matrix)
        sv.q C410, 16(matrix)
        sv.q C420, 32(matrix)
        sv.q C430, 48(matrix)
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

extern "C" Vec3 Model_GetBoneOffset(ModelTransform *, int);
extern "C" Bone *Model_GetBone(ModelTransform *, Addr);
extern "C" Mat4 *Model_GetBoneMatrix(ModelTransform *, Addr);
extern "C" Mat4 *Model_GetSkinMatrix(ModelTransform *, int);

extern "C" void Model_SetBoneWorldMatrix(ModelTransform *model, int index, const Mat4 *transform)
{
    if (index < 0 || !transform)
        return;

    Bone *bone = Model_GetBone(model, index);
    if (!bone)
        return;

    float determinant = 1.0f;
    const Mat4 &world = model->world;
    Mat4 inverseWorld __attribute__((aligned(16))) = world;
    sceVfpuMatrix4Inverse2(&inverseWorld, &determinant, &inverseWorld);
    Mat4 input = *transform;
    Mat4 corrected;
    MultiplyAttachment(&corrected, &input, &inverseWorld);
    sceVfpuMemcpy((unsigned int *)Model_GetBoneMatrix(model, index), (const unsigned int *)&corrected, sizeof(Mat4));
    ApplyBoneCorrection(&corrected, bone);
    sceVfpuMemcpy((unsigned int *)Model_GetSkinMatrix(model, index), (const unsigned int *)&corrected, sizeof(Mat4));

    int parent = bone->parent;
    if (parent >= 0) {
        Mat4 inverse __attribute__((aligned(16)));
        memcpy(&inverse, Model_GetBoneMatrix(model, parent), sizeof(Mat4));
        sceVfpuMatrix4Inverse2(&inverse, &determinant, &inverse);
        Mat4 local __attribute__((aligned(16)));
        memcpy(&local, Model_GetBoneMatrix(model, index), sizeof(Mat4));
        MultiplyAttachment(&local, &local, &inverse);
        Vec3 offset = Model_GetBoneOffset(model, index);
        local.m[12] -= offset.x;
        local.m[13] -= offset.y;
        local.m[14] -= offset.z;
        memcpy(&bone->local, &local, sizeof(Mat4));
    }
}
