#include "game/ref.h"
#include "game/types.h"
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

extern "C" int Model_FindBone(ModelTransform *, int);
extern "C" int Model_FindBoneIndex(ModelTransform *, int);
extern "C" Vec3 Model_GetBoneOffset(ModelTransform *, int);

extern "C" void Model_RebuildBone(ModelTransform *model, int id)
{
    if (!model->skeleton)
        return;

    int index = Model_FindBone(model, id);
    if (index < 0 || index >= model->skeleton->count)
        return;

    Bone *bone = &model->skeleton->bones[index];
    Mat4 *matrix = &model->matrices[index];
    Vfpu_Mat4Identity(matrix);
    for (;;) {
        ApplyBoneTransform(matrix, &bone->local);
        Vec3 offset = Model_GetBoneOffset(model, Model_FindBoneIndex(model, bone->id));
        matrix->m[12] += offset.x;
        matrix->m[13] += offset.y;
        matrix->m[14] += offset.z;
        if (bone->parent == -1) {
            sceVfpuMemcpy((unsigned int *)&model->boneTransforms[index], (const unsigned int *)matrix, sizeof(Mat4));
            ApplyBoneCorrection(matrix, &model->skeleton->bones[index]);
            break;
        }
        bone = &model->skeleton->bones[bone->parent];
    }
    model->flags |= 0x20000;
}
