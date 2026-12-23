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
    void *vertices;
};

struct MeshBatch {
    int count, type, format, parameter;
    DrawRange *ranges;
};

struct MeshGroup {
    int f0, material, count;
    MeshBatch *batches;
};

struct Mesh {
    char pad00[0x20];
    int count, bone;
    MeshGroup *groups;
    unsigned flags;
    char pad30[8];
};

extern "C" int **D_08B64DE0;
extern "C" void func_088E3674(int);
extern "C" void func_088E3728();
extern "C" int Model_EmitMaterial(ModelTransform *, int);
extern "C" void func_088FBA24(ModelTransform *, int, int, int);
extern "C" int func_088FDE48(ModelTransform *, int, int);
extern "C" Mat4 *func_088FC894(ModelTransform *, int);
extern "C" void sceVfpuMemcpy(void *, const void *, int);
extern "C" void sceGuDrawArray(int, int, int, const void *, const void *);

static inline void AdvanceCommand(int words)
{
    *D_08B64DE0 += words;
    **D_08B64DE0 = 0;
}

static inline void PushTransform(int list, const Mat4 *matrix)
{
    func_088E3674(list);
    int *cmd = *D_08B64DE0;
    cmd[0] = 0x12;
    sceVfpuMemcpy(cmd + 4, matrix, sizeof(Mat4));
    AdvanceCommand(20);
}

static inline void PopTransform(int list)
{
    func_088E3674(list);
    **D_08B64DE0 = 0x13;
    AdvanceCommand(1);
}

static inline void Draw(int queued, int primitive, int format, const DrawRange *range)
{
    if (queued) {
        int count = range->count;
        void *vertices = range->vertices;
        int *cmd = *D_08B64DE0;
        cmd[0] = 0x1D;
        cmd[1] = primitive;
        cmd[2] = format;
        cmd[3] = count;
        cmd[4] = 0;
        cmd[5] = (int)vertices;
        AdvanceCommand(6);
    } else {
        sceGuDrawArray(primitive, format, range->count, 0, range->vertices);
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

extern "C" void func_088FBF20(ModelTransform *model)
{
    int queued = 0;
    if (!model->skeleton)
        return;
    if (model->alpha != 255) {
        queued = 1;
        func_088E3674(1);
    } else {
        func_088E3674(0);
    }

    for (int m = 0; m < model->skeleton->meshCount; ++m) {
        Mesh *mesh = &model->skeleton->meshes[m];
        if (mesh->flags & 1)
            continue;

        Mat4 transform;
        const Mat4 *local = func_088FC894(model, mesh->bone);
        MultiplyAttachment(&transform, local, &model->world);
        PushTransform(1, &transform);
        PushTransform(0, &transform);
        mesh = &model->skeleton->meshes[m];
        for (int i = 0; i < mesh->count; ++i) {
            MeshGroup *group = &mesh->groups[i];
            if (group->material != -1)
                queued = Model_EmitMaterial(model, group->material);
            for (int j = 0; j < group->count; ++j) {
                MeshBatch *batch = &group->batches[j];
                if (batch->type && batch->type != 3 && batch->format)
                    func_088FBA24(model, queued, batch->parameter, batch->format);
                func_088E3728();
                DrawRange *range = batch->ranges;
                for (int k = 0; k < batch->count; ++k, ++range) {
                    int format = func_088FDE48(model, batch->format, batch->type);
                    if (range->strip)
                        Draw(queued, 4, format, range);
                    else
                        Draw(queued, 3, format, range);
                }
            }
        }
        PopTransform(0);
        PopTransform(1);
    }
}
