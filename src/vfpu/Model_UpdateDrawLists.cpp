#include "game/ref.h"
#include "game/addr.h"
#include "game/types.h"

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

struct DrawRange {
    signed char strip;
    int count;
    REF(void) vertices;
};

struct MeshBatch {
    int count, type, format, parameter;
    REF(DrawRange) ranges;
};

struct MeshGroup {
    int f0, material, count;
    REF(MeshBatch) batches;
};

struct Mesh {
    char pad00[0x20];
    int count, bone;
    REF(MeshGroup) groups;
    unsigned flags;
    char pad30[8];
};

extern "C" Mat4 *Model_GetBoneMatrix(ModelTransform *, Addr);

struct MatrixPatch {
    int type;
    REF(unsigned) commands;
};

struct BoneList {
    int count;
    REF(int) indices;
};

struct MatrixTable {
    REF(BoneList) lists;
    int listCount;
};

extern "C" int Model_PatchMaterialCmd(ModelTransform *, Addr, int, unsigned char *);
extern "C" void sceKernelDcacheWritebackRange(void *, unsigned);

static inline unsigned MatrixWord(unsigned opcode, float value)
{
    union {
        float number;
        unsigned bits;
    } word;
    word.number = value;
    return opcode | (word.bits >> 8);
}

static inline __attribute__((always_inline)) unsigned *WriteMatrix(unsigned *out, unsigned opcode, const Mat4 *matrix)
{
    *out++ = MatrixWord(opcode, matrix->m[0]);
    *out++ = MatrixWord(opcode, matrix->m[1]);
    *out++ = MatrixWord(opcode, matrix->m[2]);
    *out++ = MatrixWord(opcode, matrix->m[4]);
    *out++ = MatrixWord(opcode, matrix->m[5]);
    *out++ = MatrixWord(opcode, matrix->m[6]);
    *out++ = MatrixWord(opcode, matrix->m[8]);
    *out++ = MatrixWord(opcode, matrix->m[9]);
    *out++ = MatrixWord(opcode, matrix->m[10]);
    *out++ = MatrixWord(opcode, matrix->m[12]);
    *out++ = MatrixWord(opcode, matrix->m[13]);
    *out++ = MatrixWord(opcode, matrix->m[14]);
    return out;
}

extern "C" void Model_UpdateDrawLists(ModelTransform *model)
{
    MatrixTable *table = model->skeleton->matrixTable;
    int i;
    int changed = 0;
    for (i = 0; i < model->skeleton->materialCount; ++i) {
        MaterialUpdate *update = &model->updates[i];
        unsigned char *alpha = 0;
        if (update->alpha != 255) {
            model->flags |= 0x40;
            alpha = &update->alpha;
        }
        changed += Model_PatchMaterialCmd(model, update->id, i, alpha);
    }
    if (changed) {
        model->flags &= ~0xC0;
        sceKernelDcacheWritebackRange(model->materialData, model->materialBytes);
    }

    for (i = 0; i < model->patchCount; ++i) {
        MatrixPatch *patch = &model->patches[i];
        unsigned listAddress = (unsigned)table->lists + i * (int)sizeof(BoneList);
        unsigned *out = patch->commands;
        switch (patch->type) {
        case 0: {
            BoneList *list = (BoneList *)AS_POINTER(listAddress);
            for (int j = 0; j < list->count; ++j) {
                const Mat4 *matrix = &model->matrices[list->indices[j]];
                out = WriteMatrix(out + 2, 0x2B000000, matrix);
            }
            break;
        }
        case 1: {
            Mesh *mesh = &model->skeleton->meshes[i - table->listCount];
            Mat4 transform;
            const Mat4 *local = Model_GetBoneMatrix(model, mesh->bone);
            MultiplyAttachment(&transform, local, &model->world);
            *out++ = 0x3A000000;
            WriteMatrix(out, 0x3B000000, &transform);
            break;
        }
        }
    }
    sceKernelDcacheWritebackRange(model->commands, model->commandBytes);
}
