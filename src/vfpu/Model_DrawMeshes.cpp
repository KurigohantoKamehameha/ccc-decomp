#include "game/ref.h"
#include "game/addr.h"
#include "game/types.h"
#include "game/psp_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/render_queue.h"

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

extern "C" REF(REF(int)) g_RenderQueue;
extern "C" int Model_EmitMaterial(ModelTransform *, int);
extern "C" void Model_SetBoneMatrices(ModelTransform *, int, Addr, int);
extern "C" int Model_GetVertexFormat(ModelTransform *, int, int);
extern "C" Mat4 *Model_GetBoneMatrix(ModelTransform *, Addr);

static inline void AdvanceCommand(int words)
{
    *g_RenderQueue += words;
    **g_RenderQueue = 0;
}

static inline void PushTransform(int list, const Mat4 *matrix)
{
    RenderQueue_Select(list);
    int *cmd = *g_RenderQueue;
    cmd[0] = QUEUE_PUSH_MATRIX;
    sceVfpuMemcpy((unsigned int *)(cmd + 4), (const unsigned int *)matrix, sizeof(Mat4));
    AdvanceCommand(20);
}

static inline void PopTransform(int list)
{
    RenderQueue_Select(list);
    **g_RenderQueue = QUEUE_POP_MATRIX;
    AdvanceCommand(1);
}

static inline void Draw(int queued, int primitive, int format, const DrawRange *range)
{
    if (queued) {
        int count = range->count;
        void *vertices = range->vertices;
        int *cmd = *g_RenderQueue;
        cmd[0] = QUEUE_DRAW_ARRAY;
        cmd[1] = primitive;
        cmd[2] = format;
        cmd[3] = count;
        cmd[4] = 0;
        cmd[5] = (int)vertices;
        AdvanceCommand(6);
    } else {
        sceGuDrawArray(primitive, (void *)format, range->count, 0, range->vertices);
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

extern "C" void Model_DrawMeshes(ModelTransform *model)
{
    int queued = 0;
    if (!model->skeleton)
        return;
    if (model->alpha != 255) {
        queued = 1;
        RenderQueue_Select(RENDER_QUEUE_OVERLAY);
    } else {
        RenderQueue_Select(RENDER_QUEUE_MAIN);
    }

    for (int m = 0; m < model->skeleton->meshCount; ++m) {
        Mesh *mesh = &model->skeleton->meshes[m];
        if (mesh->flags & 1)
            continue;

        Mat4 transform;
        const Mat4 *local = Model_GetBoneMatrix(model, mesh->bone);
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
                    Model_SetBoneMatrices(model, queued, batch->parameter, batch->format);
                RenderQueue_Flush();
                DrawRange *range = batch->ranges;
                for (int k = 0; k < batch->count; ++k, ++range) {
                    int format = Model_GetVertexFormat(model, batch->format, batch->type);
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
