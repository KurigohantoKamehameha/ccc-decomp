#include "game/protos.h"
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

struct ClipPlane {
    Vec4 normal;
    float inverseLength;
    char pad14[12];
};

extern "C" char *g_Camera;
extern "C" ClipPlane D_08ADFAD0[1];
extern "C" float *Camera_GetView(void *);
extern "C" Vec4 *Vfpu_Mat4TransformVec4(Vec4 *, float *, Vec4 *);
extern "C" void Model_GetBoundSphere(ModelTransform *, Vec3 *, float *);
extern "C" void sceVfpuMatrix4RotY(Mat4 *, Mat4 *, float);
extern "C" void Mat4_InverseTransform(Mat4 *, const Mat4 *);
extern "C" void ModelClip_TransformPlane(ClipPlane *, const ClipPlane *, const Mat4 *);
extern "C" float sqrtf(float);
extern "C" float ModelClip_GetPlaneDistance(const Vec3 *, const ClipPlane *);
extern "C" void Model_BuildYawMatrix(ModelTransform *, float);
extern "C" void sceGuSetMatrix(int, const Mat4 *);
extern "C" void sceGuCallList(void *);
extern "C" int ModelClip_DrawStrip(ModelTransform *, ClipPlane *, int, int, void *, unsigned);
extern "C" int ModelClip_DrawTriangles(ModelTransform *, ClipPlane *, int, int, void *, unsigned);

extern "C" int ModelClip_Draw(ModelTransform *model)
{
    float distances[16];
    float radius;
    ClipPlane planes[16] __attribute__((aligned(16)));
    Mat4 inverse;
    Vec3 center, scaled;
    Mat4 rotation __attribute__((aligned(16)));
    Mat4 world;
    Vec4 view;
    Vfpu_Mat4TransformVec4(&view, Camera_GetView(g_Camera + 0x50), &model->position);
    if (model->skeleton->radius * model->scale - view.z < 0.0f)
        return 1;

    int count = 0;
    Model_GetBoundSphere(model, &center, &radius);
    radius *= 0.1f;
    scaled.z = scaled.y = scaled.x = center.x * 0.1f;
    Vfpu_Mat4Identity(&rotation);
    sceVfpuMatrix4RotY(&rotation, &rotation, model->rotation.y);
    TranslateMatrix(&world, &rotation, &model->position);
    Mat4_InverseTransform(&inverse, &world);

    int planeIndex = 0;
    ClipPlane *source = D_08ADFAD0;
    for (; planeIndex < 5; ++planeIndex, ++source) {
        if (source->normal.x == 0 && source->normal.y == 0 && source->normal.z == 0)
            continue;
        ModelClip_TransformPlane(&planes[count], source, &inverse);
        float x = planes[count].normal.x;
        float y = planes[count].normal.y;
        float z = planes[count].normal.z;
        planes[count].inverseLength = 1.0f / sqrtf(x * x + y * y + z * z);
        distances[count] = ModelClip_GetPlaneDistance(&scaled, &planes[count]);
        if (planeIndex == 0) {
            if (!(distances[count] <= radius * 1.5f))
                break;
        } else if (distances[count] < radius) {
            ++count;
        }
    }
    Model_BuildYawMatrix(model, model->rotation.y);
    if (!count)
        return 0;

    sceGuSetMatrix(2, &model->world);
    int material = -1;
    for (int i = 0; i < model->skeleton->meshCount; ++i) {
        Mesh *mesh = &model->skeleton->meshes[i];
        for (int j = 0; j < mesh->count; ++j) {
            MeshGroup *group = &mesh->groups[j];
            if (group->material != -1 && material != group->material) {
                sceGuCallList((void *)model->updates[group->material].id);
                material = group->material;
            }
            for (int k = 0; k < group->count; ++k) {
                MeshBatch *batch = &group->batches[k];
                DrawRange *range = batch->ranges;
                if (batch->type != 7)
                    continue;
                for (int r = 0; r < batch->count; ++r, ++range) {
                    if (range->strip)
                        ModelClip_DrawStrip(model, planes, count, batch->type, range->vertices, range->count);
                    else
                        ModelClip_DrawTriangles(model, planes, count, batch->type, range->vertices, range->count);
                }
            }
        }
    }
    return 1;
}
