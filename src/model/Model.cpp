#include "game/model.h"
#include "game/file_funcs.h"
#include "game/heap3_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_globals.h"
#include "game/model_data.h"
#include "game/model_funcs.h"
#include "game/model_globals.h"
#include "game/model_parts.h"
#include "game/motion.h"
#include "game/motion_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/psp_funcs.h"
#include "game/render_queue_globals.h"
#include "game/tex_data_funcs.h"
#include "game/tex_ref.h"
#include "game/tex_ref_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"
#include "game/render_queue.h"

extern "C" {
extern char D_08ADF190[];
extern void Model_Reset(Model *model);
void *func_0898854C(char *, int, int, void *(*)(void *), int);
void *__vec_new(void *, int, int, void *(*)(void *));
extern int __vec_delete(int, int, int, void *, int, int);
extern int D_08A29930[];
}

void *Model_Ctor(void *model)
{
    Vfpu_Mat4Identity(D_08ADF190);
    Model_Reset((Model *)model);
    Model_ClearMotions((Model *)model);
    return model;
}

typedef struct B B;

struct B {
    char pad[0x70];
    char v[12];
};

void Model_Dtor(Model *model, int flag)
{
    if (model) {
        Model_Unload(model);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), model);
    }
}

void Model_Unload(Model *model)
{
    Model_ReleaseDrawLists(model);
    if (!(((int)model->skinMatrices) == 0)) {
        Model_FreeMemory(model, model->skinMatrices);
        model->skinMatrices = (Mat4 *)0;
    }
    if (!(((int)model->boneMatrices) == 0)) {
        Model_FreeMemory(model, model->boneMatrices);
        model->boneMatrices = (Mat4 *)0;
    }
    if (!(((int)model->textures) == 0)) {
        __vec_delete(((int)model->textures), -1, 0x18, &TexRef_Dtor, 0x1, 0);
        model->textures = (void *)0;
    }
    if (!(model->tagged8 != 0)) {
        if (!(((int)model->data) == 0)) {
            ObjFile_FindValueByKey(((int)model->data));
            Model_DeleteTextures(model);
            File_Free(model->data);
            model->data = (void *)0;
        }
    }
}

typedef struct UnloadB UnloadB;

struct UnloadB {
    char pad[0x70];
    char v[12];
};

void Model_ResetPlayback(void *modelArg)
{
    long new_var;
    if (((Model *)modelArg)->data != 0) {
        Model *model = (Model *)modelArg;
        model->motionPaused = 0;
        model->frame = 0.0f;
        model->uvTime = 0.0f;
        model->colorTime = 0.0f;
        model->materialTime = 0.0f;
        model->uvPaused = 0;
        model->colorPaused = 0;
        model->materialPaused = 0;
        model->blendTime = 0.0f;
        model->nextFrame = 0.0f;
        model->color = 0xFF9B9B9B;
        new_var = 0xFF;
        model->alpha = new_var;
        model->flags |= MODEL_ALPHA_SET;
        Model_SetMeshVisible(model, 0, 1);
        Model_BuildBindPose(model);
    }
}

void Model_Load(unsigned int *model, unsigned int path, unsigned int flags, unsigned char tagged)
{
    unsigned int uVar1;
    unsigned int loadMode;
    unsigned int size;
    unsigned int new_var;
    loadMode = 0;
    if (((flags ^ 0) & MODEL_LOAD_MODE_4) != 0) {
        loadMode = FILE_AT_HEAP_END;
    }
    uVar1 = (unsigned int)File_Load((const char *)path, loadMode, (int *)&size, 0xffffffff, 0, 0);
    ((Model *)model)->data = (void *)uVar1;
    new_var = ((Model *)model)->flags;
    ((Model *)model)->flags = new_var | flags;
    ((Model *)model)->useTaggedHeap = tagged;
    Model_Relocate((Model *)model);
    if ((((Model *)model)->flags & MODEL_OWN_TEXTURES) != 0) {
        Model_CreateTextures((Model *)model);
    }
    Model_CreateInstanceData((Model *)model, tagged);
    sceKernelDcacheWritebackRange(((Model *)model)->data, size);
}

typedef struct LoadB LoadB;

struct LoadB {
    char pad[0x70];
    char v[12];
};

void Model_ClearMotions(Model *model)
{
    int i;
    model->motionCount = 0;
    for (i = 0; i < 32; i++)
        model->motions[i] = 0;
}

void *Model_NewMemoryOrFail(Model *model, unsigned int size)
{
    return Heap_NewOrFail(
        Heap_Get(HEAP_GAME), size, 0x23, 0x10, "p:/Game2/Fate/Fate/IePSPlib/Graphic/3D/IePSPModel.cpp", 0x382);
}

void *Model_NewTaggedMemoryOrFail(Model *model, unsigned int size)
{
    return Heap_NewTaggedOrFail(
        Heap_Get(HEAP_GAME), size, 0x23, 0x10, "p:/Game2/Fate/Fate/IePSPlib/Graphic/3D/IePSPModel.cpp", 0x38F);
}

void Model_FreeMemory(Model *unused, void *ptr)
{
    if (ptr)
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), ptr);
}

void Model_AddMotion(Model *model, Motion *motion)
{
    if (motion) {
        for (int i = 0; i < model->motionCount; i++) {
            if (model->motions[i] == motion)
                return;
        }
        for (int i = 0; i < 32; i++) {
            if (model->motions[i])
                continue;
            model->motions[i] = motion;
            model->motionCount++;
            break;
        }
    }
}

void Model_RemoveMotion(Model *model, Motion *v)
{
    int i;
    for (i = 0; i < 32; i++) {
        if (model->motions[i] == v) {
            model->motions[i] = 0;
            if (model->motion == v)
                model->motion = 0;
            model->motionCount--;
            return;
        }
    }
}

struct MotionListener {
    virtual void OnMotion(Model *, Motion *, int, int);
};

void Model_PlayMotion(Model *model, int kind, int key, unsigned char loop, unsigned char fade, float time)
{
    Motion *motion = 0;
    model->loop = loop;
    int idx = -1;
    if (kind == 0) {
        if (key < 0 || key >= 32)
            return;
        motion = (Motion *)model->motions[key];
        idx = key;
    } else if (kind == 1) {
        for (int i = 0; i < model->motionCount; i++) {
            Motion *motions = (Motion *)model->motions[i];
            if (motions && motions->id == key) {
                motion = motions;
                idx = i;
                break;
            }
        }
    }
    if (motion) {
        if (fade == 1 && model->motion && model->nextMotion != model->motion && model->motion != motion) {
            model->nextMotion = model->motion;
            if (model->flags & MODEL_KEEPS_OLD_MOTION) {
                model->blendTime = model->frame;
                if (model->blendTime > Motion_GetLength((Motion *)model->nextMotion))
                    model->blendTime = Motion_GetLength((Motion *)model->nextMotion);
                model->nextFrame = 1.0f / model->blendStep;
                if (model->nextFrame > Motion_GetLength(motion))
                    model->nextFrame = Motion_GetLength(motion);
            } else {
                model->blendTime = model->frame;
                model->nextFrame = 0.0f;
            }
            model->blend = 0.0f;
            model->frame = 0.0f;
        } else {
            model->blend = 1.0f;
        }
        model->motion = motion;
        model->frame = time < 0.0f ? 0.0f : time;
    }
    model->rangeStart = -1.0f;
    model->rangeEnd = -1.0f;
    if (model->boneListener)
        ((MotionListener *)model->boneListener)->OnMotion(model, (Motion *)model->motion, kind, idx);
}

void Model_PlayMotionRange(
    Model *model, int a1, int a2, unsigned char a3, unsigned char a4, float f0, float f1, float f2, float f3)
{
    Model_PlayMotion(model, a1, a2, a3, a4, f0);
    model->speedScale = f2;
    model->rangeStart = f0;
    model->rangeEnd = f1;
    if (a4 != 0 && f3 >= 0.0f) {
        model->blend = f3;
    }
}

void Model_AdvanceMotion(Model *model)
{
    if (!((int)model->data))
        return;
    float delta = model->speed * model->speedScale;
    if (((int)model->motion)) {
        if (model->blend != 1.0f) {
            model->blend += model->blendStep;
            if (!(model->blend < 1.0f)) {
                model->blend = 1.0f;
                model->frame = model->nextFrame;
            }
        }
        model->frame += delta;
    } else {
        model->frame += delta;
    }
    if (!((int)model->motion))
        return;
    {
        float end = Motion_GetLength((Motion *)model->motion);
        float h, lo, frame, hi, l;
        h = model->rangeEnd;
        frame = model->frame;
        hi = end;
        lo = 0.0f;
        l = model->rangeStart;
        if (!(h < 0.0f))
            hi = h;
        if (!(l < 0.0f))
            lo = l;
        if (model->loop) {
            if (frame > hi) {
                model->frame = lo;
                frame = lo;
            }
            if (frame < lo)
                model->frame = hi;
        } else {
            if (frame > hi)
                model->frame = hi;
        }
    }
}

void Model_SetBoneMatrices(void *model, unsigned char record, int *indices, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        float *m = ((Model *)model)->skinMatrices[indices[i]].m;
        if (record) {
            int *cmd = (int *)*g_RenderQueue;
            cmd[0] = QUEUE_BONE_MATRIX;
            cmd[1] = i;
            sceVfpuMemcpy((unsigned int *)(cmd + 4), (const unsigned int *)m, 0x40);
            *g_RenderQueue += 0x50;
            *(int *)*g_RenderQueue = 0;
        } else
            sceGuBoneMatrix(i, m);
    }
}

void Model_GetBounds(Model *model, Vec4 *hi, Vec4 *lo)
{
    Vec4 b, a;
    a.x = ((ModelData *)model->data)->boundsMin.x * model->scale;
    a.y = ((ModelData *)model->data)->boundsMin.y * model->scale;
    a.z = ((ModelData *)model->data)->boundsMin.z * model->scale;
    b.x = ((ModelData *)model->data)->boundsMax.x * model->scale;
    b.y = ((ModelData *)model->data)->boundsMax.y * model->scale;
    b.z = ((ModelData *)model->data)->boundsMax.z * model->scale;
    if (hi) {
        hi->x = b.x;
        hi->y = b.y;
        hi->z = b.z;
    }
    if (lo) {
        lo->x = a.x;
        lo->y = a.y;
        lo->z = a.z;
    }
}

void Model_GetBoundSphere(Model *model, Vec3 *outPos, float *outW)
{
    struct Vec3 pos;
    float w;
    pos.x = ((struct ModelData *)model->data)->center.x;
    pos.y = ((struct ModelData *)model->data)->center.y;
    pos.z = ((struct ModelData *)model->data)->center.z;
    w = ((struct ModelData *)model->data)->radius;
    if (outPos) {
        outPos->x = pos.x;
        outPos->y = pos.y;
        outPos->z = pos.z;
    }
    if (!outW)
        return;
    *outW = w;
}

int Model_GetSkinMatrix(Model *model, int index)
{
    if (index < 0) {
        return 0;
    }
    return (((int)model->skinMatrices) + (index << 6));
}

void *Model_GetBoneMatrix(Model *model, int i)
{
    if (i < 0)
        return 0;
    return &model->boneMatrices[i];
}

int Model_FindBone(Model *model, int id)
{
    if (id >= 0) {
        ModelData *data = ((ModelData *)model->data);
        if (data) {
            ModelBone *bone = ((ModelBone *)data->bones);
            int n = data->boneCount;
            int i;
            for (i = 0; i < n; i++, bone++) {
                if (bone->id == id)
                    return i;
            }
        }
        return -1;
    }
    return -1;
}

int Model_GetBoneId(Model *model, int i)
{
    ModelData *data = ((ModelData *)model->data);
    if (!data)
        return -1;
    if (i < 0 || i >= data->boneCount)
        return -1;
    return data->bones[i].id;
}

ModelBone *Model_GetBone(Model *model, int i)
{
    ModelData *data = ((ModelData *)model->data);
    if (data && i >= 0 && i < data->boneCount)
        return &((ModelBone *)data->bones)[i];
    return 0;
}

ModelBone *Model_GetBoneById(Model *model, int id)
{
    return Model_GetBone(model, Model_FindBone(model, id));
}

void Model_GetWorldMatrixById(Model *model, int id, void *x)
{
    if (model->data)
        Model_GetBoneWorldMatrix(model, (void *)Model_FindBone(model, id), x);
}

void Model_SetScale(Model *model, float scale)
{
    model->scale = scale;
}

int Model_FindBoneByName(Model *model, const char *name)
{
    ModelBone *items = ((ModelData *)model->data)->bones;
    int i = 0;
    if (i < ((ModelData *)model->data)->boneCount) {
        ModelBone *bone = items + i;
        do {
            if (strcmp(bone->name, name) == 0)
                return i;
            ++i;
            ++bone;
        } while (i < ((ModelData *)model->data)->boneCount);
    }
    return -1;
}

int Model_FindBoneIndex(Model *model, int id)
{
    ModelData *data = (ModelData *)model->data;
    ModelBone *items;
    int i;
    if (data == 0)
        return -1;
    items = data->bones;
    i = 0;
    if (i < data->boneCount) {
        ModelBone *bone = items;
        do {
            if (bone->id == id)
                return i;
            ++i;
            ++bone;
        } while (i < data->boneCount);
    }
    return -1;
}

bool Model_IsMotionDone(Model *model)
{
    if (model->motion == 0)
        return 1;
    if (model->loop)
        return 1;
    return !(model->frame < Motion_GetLength((Motion *)model->motion));
}

void Model_InitFrom(Model *model, Model *src, unsigned int flags, unsigned char tagged)
{
    model->tagged8 = 1;
    model->data = src->data;
    model->flags |= flags;
    Model_CreateInstanceData(model, tagged);
}

char *Model_FindMesh(int modelArg, char *name)
{
    ModelData *data = (ModelData *)((Model *)modelArg)->data;
    if (data != 0) {
        int i = 0;
        int offset = 0;
        if (i < data->meshCount) {
            do {
                char *meshName = (char *)data->meshes + offset;
                if (strcmp(meshName, name) == 0) {
                    return meshName;
                }
                data = (ModelData *)((Model *)modelArg)->data;
                i++;
                offset += sizeof(ModelMesh);
            } while (i < data->meshCount);
        }
    }
    return 0;
}

void Model_ShowMesh(Model *model, const char *name, unsigned char show)
{
    struct ModelMesh *mesh = 0;
    int i;
    if (((struct ModelData *)model->data) == 0)
        return;
    if (model->flags & MODEL_HAS_DRAW_LISTS) {
        Model_SetPartVisibleByName(model, name, show);
        return;
    }
    for (i = 0; i < ((struct ModelData *)model->data)->meshCount; i++) {
        mesh = &((struct ModelData *)model->data)->meshes[i];
        if (!name || strcmp(mesh->name, name) == 0) {
            if (!show)
                mesh->flags |= MESH_HIDDEN;
            else
                mesh->flags &= ~MESH_HIDDEN;
        }
    }
}

void Model_SetMeshVisible(Model *model, int i, unsigned char on)
{
    struct ModelData *data = (ModelData *)model->data;
    if (!data || i >= data->meshCount || i < 0)
        return;
    if (model->flags & MODEL_HAS_DRAW_LISTS) {
        Model_SetPartVisible(model, i, on);
        return;
    }
    if (!on)
        ((struct ModelMesh *)data->meshes)[i].flags |= MESH_HIDDEN;
    else
        ((struct ModelMesh *)data->meshes)[i].flags &= ~MESH_HIDDEN;
}

void Model_SetFlags(Model *model, unsigned int mask)
{
    model->flags |= mask;
}

void Model_ClearFlags(Model *model, unsigned int mask)
{
    model->flags &= ~mask;
}

void Model_SetBaseModel(Model *model, Model *model2)
{
    model->baseModel = model2;
}

void Model_EnableBoneOffsets(Model *model)
{
    model->useBoneOffsets = 1;
}

void Model_DisableBoneOffsets(Model *model)
{
    model->useBoneOffsets = 0;
}

ModelBone *Model_FindBaseBone(Model *model, int id)
{
    Model *baseModel = model->baseModel;
    ModelData *data;
    int i;
    if (!baseModel)
        return 0;
    data = ((ModelData *)baseModel->data);
    if (!data)
        return 0;
    for (i = 0; i < data->boneCount; i++) {
        ModelBone *bone = &data->bones[i];
        if (bone->id == id)
            return bone;
    }
    return 0;
}

void Model_SetRootMode(Model *model, int mode)
{
    model->rootMode = mode;
}

int Model_GetVertexFormat(Model *model, int b, int i)
{
    return D_08A29930[i];
}

typedef struct GetVertexFormatB GetVertexFormatB;

struct GetVertexFormatB {
    char pad[0x70];
    char v[12];
};

void Model_RebuildBonesPruned(void *model, int rootId, int skipIds, int count)
{
    const char *boneName;

    if (((Model *)model)->data != 0) {
        boneName = (const char *)Model_GetBoneById((Model *)model, rootId);
        if ((boneName != 0) && (Model_FindBoneByName((Model *)model, boneName) >= 0)) {
            Model_RebuildBoneTreePruned((Model *)model, rootId, (int *)skipIds, count);
        }
    }
}

void Model_RebuildBoneTreePruned(Model *model, int id, int *skipIds, int count)
{
    unsigned short skipChild, skipSibling;
    struct ModelBone *child, *sibling;
    struct ModelBone *rootBone = Model_GetBoneById(model, id);
    if (!rootBone)
        return;
    Model_RebuildBone(model, rootBone->id);
    skipChild = 0;
    child = Model_GetBone(model, rootBone->child);
    if (!child)
        skipChild = 1;
    if (skipIds && count && !skipChild) {
        int i;
        for (i = 0; i < count; i++) {
            if (skipIds[i] == child->id) {
                skipChild = 1;
                break;
            }
        }
    }
    if (!skipChild)
        Model_RebuildBoneTreePruned(model, child->id, skipIds, count);
    skipSibling = 0;
    sibling = Model_GetBone(model, rootBone->nextSibling);
    if (!sibling)
        skipSibling = 1;
    if (skipIds && count && !skipSibling) {
        int i;
        for (i = 0; i < count; i++) {
            if (skipIds[i] == sibling->id) {
                skipSibling = 1;
                break;
            }
        }
    }
    if (!skipSibling)
        Model_RebuildBoneTreePruned(model, sibling->id, skipIds, count);
}

void Model_RebuildBonesSkipping(int model, unsigned int rootId, unsigned int skipIds, unsigned int count)
{
    const char *boneName;
    if (((((Model *)model)->data) != 0) &&
        ((boneName = (const char *)Model_GetBoneById((Model *)model, rootId), boneName != 0)) &&
        (Model_FindBoneByName((Model *)model, boneName) >= 0)) {
        Model_RebuildBoneTreeSkipping((void *)model, rootId, (int *)skipIds, count, 0);
    }
}

#define VISIT(BONE, I)                                                                                                 \
    id = BONE->id;                                                                                                     \
    if (list && n) {                                                                                                   \
        for (I = 0; I < n; I++) {                                                                                      \
            if (list[I] == id) {                                                                                       \
                found = true;                                                                                          \
                break;                                                                                                 \
            }                                                                                                          \
        }                                                                                                              \
    }                                                                                                                  \
    if (!found)                                                                                                        \
        Model_RebuildBoneTreeSkipping(m, id, list, n, 0);                                                              \
    else                                                                                                               \
        Model_RebuildBoneTreeSkipping(m, id, list, n, 1);

void Model_RebuildBoneTreeSkipping(void *m, int root, int *list, int n, unsigned char skip)
{
    ModelBone *bone = Model_GetBoneById((Model *)m, root);
    if (bone) {
        int id;
        int i, j;
        bool found = false;
        if (!skip) {
            Model_RebuildBone(m, bone->id);
            ModelBone *child = Model_GetBone((Model *)m, bone->child);
            if (child) {
                VISIT(child, i)
            }
        }
        found = false;
        bone = Model_GetBone((Model *)m, bone->nextSibling);
        if (bone) {
            VISIT(bone, j)
        }
        found = false;
    }
}

typedef struct BoneHit {
    ModelBone *bone;
    int index;
} BoneHit;

int Model_FindChildBones(Model *model, ModelBone *modelBone, void *out, int *count)
{
    ModelData *data;
    ModelBone *bones;
    int n, i;
    *count = 0;
    data = (ModelData *)model->data;
    bones = data->bones;
    n = data->boneCount;
    if (bones == 0)
        return 0;
    if (n <= 0 || n >= 0x100)
        return 0;
    for (i = 0; i < n; i++) {
        if (bones[i].parent >= 0 && bones[bones[i].parent].id == modelBone->id) {
            ((BoneHit *)out)[*count].bone = &bones[i];
            ((BoneHit *)out)[*count].index = i;
            (*count)++;
        }
    }
    return *count > 0;
}

Vec3 Model_GetBoneOffset(Model *model, int idx)
{
    Vec3 result;
    result.x = 0.0f;
    result.y = 0.0f;
    result.z = 0.0f;
    if (!((ModelData *)model->data) || idx < 0 || idx >= ((ModelData *)model->data)->boneCount ||
        !((Model *)model->baseModel))
        return result;
    if (model->useBoneOffsets != 1) {
        idx = 0;
    } else {
        ModelBone *bone = &((ModelData *)model->data)->bones[idx];
        for (int i = 0; i < ((ModelData *)((Model *)model->baseModel)->data)->boneCount; i++) {
            if (bone->id == ((ModelData *)((Model *)model->baseModel)->data)->bones[i].id) {
                ModelBone *f = &((ModelData *)((Model *)model->baseModel)->data)->bones[i];
                Pos3 t;
                Pos3 p(bone->position.x, bone->position.y, bone->position.z),
                    q(f->position.x, f->position.y, f->position.z), d;
                Vfpu_Vec3Sub(&d, &p, &q);
                t.x = d.x;
                t.y = d.y;
                t.z = d.z;
                result = *(Vec3 *)&t;
                return result;
            }
        }
    }
    return result;
}

void Model_Reset(Model *model)
{
    model->data = 0;
    model->motion = 0;
    model->scale = 1.0f;
    model->position.x = 0.0f;
    model->position.y = 0.0f;
    model->position.z = 0.0f;
    ((float *)model)[7] = 1.0f;
    model->rotation.x = 0.0f;
    model->rotation.y = 0.0f;
    model->rotation.z = 0.0f;
    ((float *)model)[11] = 1.0f;
    model->skinMatrices = 0;
    model->boneMatrices = 0;
    model->textures = 0;
    model->alpha = 0xff;
    model->loop = 1;
    model->tagged8 = 0;
    model->blendStep = 0.25f;
    model->blend = 1.0f;
    model->nextMotion = 0;
    model->frame = 0.0f;
    model->speed = 2.0f;
    model->rangeStart = -1.0f;
    model->rangeEnd = -1.0f;
    model->speedScale = 1.0f;
    model->uvTime = 0.0f;
    model->uvSpeed = 2.0f;
    model->uvSpeedScale = 1.0f;
    model->uvAnim = 0;
    model->colorTime = 0.0f;
    model->colorSpeed = 2.0f;
    model->colorSpeedScale = 1.0f;
    model->colorAnim = 0;
    model->motionCount = 0;
    model->materialTime = 0.0f;
    model->materialSpeed = 2.0f;
    model->materialSpeedScale = 1.0f;
    model->materialAnim = 0;
    model->motionPaused = 0;
    model->uvPaused = 0;
    model->colorPaused = 0;
    model->materialPaused = 0;
    model->blendTime = 0.0f;
    model->nextFrame = 0.0f;
    model->flags = 0;
    model->rootMode = -1;
    model->rootScaleX = 1.0f;
    model->rootScaleY = 1.0f;
    model->rootScaleZ = 1.0f;
    model->color = -0x646465;
    model->rotations = 0;
    model->f1E8 = 0;
    model->shapeMotion = 0;
    model->boneListener = 0;
    model->baseModel = 0;
    model->useBoneOffsets = 0;
    model->bones = 0;
    model->boneBuffer = 0;
    model->parts = 0;
    model->partBuffer = 0;
    model->materials = 0;
    model->materialBuffer = 0;
    model->fogNear = 0.0f;
    model->fogFar = 0.0f;
    model->fogColor = 0;
    model->useTaggedHeap = 0;
    Vfpu_Mat4Identity(&model->matrix);
    return;
}

inline struct TexRef *NewPool(int m)
{
    struct TexRef *texture = 0;
    int n;
    int p = (int)Heap3_NewArrayTagged((n = m) * sizeof(struct TexRef) + g_ArrayHeaderSize, 1);
    if (p) {
        int zd = g_ArrayHeaderSize;
        texture = (struct TexRef *)func_0898854C(
            (char *)(p + zd), n, sizeof(struct TexRef), (void *(*)(void *))TexRef_Ctor, 0);
    }
    return texture;
}

void Model_CreateInstanceData(Model *model, unsigned char tagged)
{
    model->useTaggedHeap = tagged;
    if (model->skinMatrices) {
        Model_FreeMemory(model, model->skinMatrices);
        model->skinMatrices = 0;
    }
    if (model->boneMatrices) {
        Model_FreeMemory(model, model->boneMatrices);
        model->boneMatrices = 0;
    }
    int size = ((ModelData *)model->data)->boneCount * sizeof(struct Mat44);
    if (tagged) {
        model->skinMatrices = (Mat4 *)Model_NewTaggedMemoryOrFail(model, size);
        model->boneMatrices = (Mat4 *)Model_NewTaggedMemoryOrFail(model, size);
    } else {
        model->skinMatrices = (Mat4 *)Model_NewMemoryOrFail(model, size);
        model->boneMatrices = (Mat4 *)Model_NewMemoryOrFail(model, size);
    }
    for (int i = 0; i < ((ModelData *)model->data)->boneCount; i++) {
        Vfpu_Mat4Identity(&model->skinMatrices[i]);
        Vfpu_Mat4Identity(&model->boneMatrices[i]);
    }
    if (tagged)
        model->textures = NewPool(((ModelData *)model->data)->textureCount);
    else
        model->textures = __vec_new(
            0, ((ModelData *)model->data)->textureCount, sizeof(struct TexRef), (void *(*)(void *))TexRef_Ctor);
    if (!(((ModelData *)model->data)->flags & MODEL_DATA_OWN_TEXTURES)) {
        for (int i = 0; i < ((ModelData *)model->data)->textureCount; i++) {
            void *t = ((ModelData *)model->data)->textures[i].texture;
            if (t)
                TexRef_SetTexture(&((TexRef *)model->textures)[i], t);
        }
    } else {
        for (int i = 0; i < ((ModelData *)model->data)->textureCount; i++) {
            void *t = ((ModelData *)model->data)->textures[i].texture;
            if (t) {
                if (((ModelData *)model->data)->textureResources[i])
                    TexRef_SetTexture(&((TexRef *)model->textures)[i], ((ModelData *)model->data)->textureResources[i]);
                else
                    TexRef_SetTexture(&((TexRef *)model->textures)[i], t);
            }
        }
    }
    Model_BuildBindPose(model);
    if (((ModelData *)model->data)->flags & MODEL_DATA_HAS_DRAW_PACK)
        Model_BuildDrawLists(model);
}

#define Rel(v, a) ((v) ? (v) + (int)(a) : 0)

struct BoneHitList {
    int cnt;
    BoneHit hits[256];
};

void Model_Relocate(Model *model)
{
    if (((ModelData *)model->data)->flags & MODEL_DATA_RELOCATED)
        return;
    ((ModelData *)model->data)->materials =
        (ModelMaterial *)Rel((int)((ModelData *)model->data)->materials, (int *)&((ModelData *)model->data)->materials);
    ((ModelData *)model->data)->bones =
        (ModelBone *)Rel((int)((ModelData *)model->data)->bones, (int *)&((ModelData *)model->data)->bones);
    ((ModelData *)model->data)->textures =
        (ModelTexture *)Rel((int)((ModelData *)model->data)->textures, (int *)&((ModelData *)model->data)->textures);
    {
        ModelBone *bone = ((ModelData *)model->data)->bones;
        for (int i = 0; i < ((ModelData *)model->data)->boneCount; i++, bone++) {
            if (bone->flags & 2)
                bone->sibling = Rel(bone->sibling, &bone->sibling);
        }
    }
    ModelTexture *texture = ((ModelData *)model->data)->textures;
    for (int i = 0; i < ((ModelData *)model->data)->textureCount; i++)
        TexData_Relocate(&texture[i]);
    ((ModelData *)model->data)->meshes =
        (ModelMesh *)Rel((int)((ModelData *)model->data)->meshes, (int *)&((ModelData *)model->data)->meshes);
    ModelMesh *meshes = ((ModelData *)model->data)->meshes;
    for (int i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        meshes[i].groups = (MeshGroup *)Rel((int)meshes[i].groups, &meshes[i].groups);
        MeshGroup *groups = meshes[i].groups;
        for (int j = 0; j < meshes[i].count; j++) {
            groups[j].batches = (MeshBatch *)Rel((int)groups[j].batches, &groups[j].batches);
            MeshBatch *batches = groups[j].batches;
            for (int k = 0; k < groups[j].count; k++) {
                batches[k].parameter = Rel(batches[k].parameter, &batches[k].parameter);
                batches[k].ranges = (DrawRange *)Rel((int)batches[k].ranges, &batches[k].ranges);
                DrawRange *ranges = batches[k].ranges;
                for (int m = 0; m < batches[k].count; m++)
                    ranges[m].vertices = (void *)Rel((int)ranges[m].vertices, &ranges[m].vertices);
            }
        }
    }
    if (((ModelData *)model->data)->flags & MODEL_DATA_HAS_DRAW_PACK) {
        ((ModelData *)model->data)->drawPack = (ModelDrawPack *)Rel(
            (int)((ModelData *)model->data)->drawPack, (int *)&((ModelData *)model->data)->drawPack);
        Model_RelocateMorph(model);
    }
    {
        ModelBone *bone = ((ModelData *)model->data)->bones;
        for (int i = 0; i < ((ModelData *)model->data)->boneCount; i++, bone++)
            bone->nextSibling = -1;
    }
    ModelBone *bone;
    BoneHitList list;
    list.cnt = 0;
    for (int i = 0; i < 256; i++) {
        list.hits[i].bone = 0;
        list.hits[i].index = -1;
    }
    bone = ((ModelData *)model->data)->bones;
    for (int i = 0; i < ((ModelData *)model->data)->boneCount; i++, bone++) {
        if (Model_FindChildBones(model, bone, list.hits, &list.cnt) == 1) {
            if (i != list.hits[0].index)
                bone->child = list.hits[0].index;
            for (int j = 0; j < list.cnt - 1; j++)
                list.hits[j].bone->nextSibling = list.hits[j + 1].index;
        }
    }
    ((ModelData *)model->data)->flags |= MODEL_DATA_RELOCATED;
}

void Model_SetPartVisibleByName(Model *model, const char *name, unsigned char on)
{
    int i;
    for (i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        ModelMesh *mesh = &((ModelData *)model->data)->meshes[i];
        if (!name || strcmp(mesh->name, name) == 0) {
            unsigned int *cmd = ((ModelPartCmds *)model->parts)[i].commands;
            unsigned int flags = ((ModelPartCmds *)model->parts)[i].flags;
            if (!on) {
                if (!(flags & MESH_HIDDEN)) {
                    *cmd++ = 0x10000000 | ((((unsigned int)((ModelPartCmds *)model->parts)[i].end) >> 24) & 0xF) << 16;
                    *cmd = 0x08000000 | (((unsigned int)((ModelPartCmds *)model->parts)[i].end) & 0xFFFFFF);
                    sceKernelDcacheWritebackRange(((ModelPartCmds *)model->parts)[i].commands, 8);
                    ((ModelPartCmds *)model->parts)[i].flags |= MESH_HIDDEN;
                }
            } else {
                if (flags & MESH_HIDDEN) {
                    *cmd++ = 0x10000000 | ((((unsigned int)cmd + 8) >> 24) & 0xF) << 16;
                    *cmd = 0x08000000 | (((unsigned int)((ModelPartCmds *)model->parts)[i].commands + 8) & 0xFFFFFF);
                    sceKernelDcacheWritebackRange(((ModelPartCmds *)model->parts)[i].commands, 8);
                    ((ModelPartCmds *)model->parts)[i].flags &= ~MESH_HIDDEN;
                }
            }
        }
    }
}

typedef struct SetPartVisibleByNameB SetPartVisibleByNameB;

struct SetPartVisibleByNameB {
    char pad[0x70];
    char v[12];
};

void Model_SetPartVisible(Model *model, int i, unsigned char on)
{
    unsigned int *cmd = ((ModelPartCmds *)model->parts)[i].commands;
    unsigned int flags = ((ModelPartCmds *)model->parts)[i].flags;
    if (!on) {
        if (!(flags & MESH_HIDDEN)) {
            *cmd++ = 0x10000000 | ((((unsigned int)((ModelPartCmds *)model->parts)[i].end) >> 24) & 0xF) << 16;
            *cmd = 0x08000000 | (((unsigned int)((ModelPartCmds *)model->parts)[i].end) & 0xFFFFFF);
            sceKernelDcacheWritebackRange(((ModelPartCmds *)model->parts)[i].commands, 8);
            ((ModelPartCmds *)model->parts)[i].flags |= MESH_HIDDEN;
        }
    } else {
        if (flags & MESH_HIDDEN) {
            *cmd++ = 0x10000000 | ((((unsigned int)cmd + 8) >> 24) & 0xF) << 16;
            *cmd = 0x08000000 | (((unsigned int)((ModelPartCmds *)model->parts)[i].commands + 8) & 0xFFFFFF);
            sceKernelDcacheWritebackRange(((ModelPartCmds *)model->parts)[i].commands, 8);
            ((ModelPartCmds *)model->parts)[i].flags &= ~MESH_HIDDEN;
        }
    }
}

typedef struct SetPartVisibleB SetPartVisibleB;

struct SetPartVisibleB {
    char pad[0x70];
    char v[12];
};

#define REL(T, x) ((x) = (T)((x) ? (int)(x) + (int)&(x) : 0))

void Model_RelocateMorph(Model *model)
{
    ModelDrawPack *pack = ((ModelData *)model->data)->drawPack;
    unsigned int ****prims;
    int i, j, k, x;
    REL(ModelBoneSet *, pack->sets);
    REL(ModelMatCmdList *, pack->mats);
    REL(unsigned int ****, pack->prims);
    for (i = 0; (int)pack->numSets > i; i++)
        REL(int *, pack->sets[i].bones);
    prims = pack->prims;
    for (i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        ModelMesh *mesh = &((ModelData *)model->data)->meshes[i];
        REL(unsigned int ***, prims[i]);
        for (j = 0; (int)j < mesh->count; j++) {
            MeshGroup *group = &mesh->groups[j];
            REL(unsigned int **, prims[i][j]);
            for (k = 0; k < group->count; k++) {
                DrawRange *range;
                MeshBatch *batch = &group->batches[k];
                unsigned int *cmd;
                REL(unsigned int *, prims[i][j][k]);
                unsigned int *primCmds = prims[i][j][k];
                range = batch->ranges;
                cmd = (unsigned int *)primCmds;
                int vfmt = Model_GetVertexFormat(model, batch->format, batch->type);
                for (x = 0; batch->count > x; x++) {
                    if (range->strip) {
                        *cmd++ = (vfmt & 0xFFFFFF) | 0x12000000;
                        *cmd++ = (0xF & (((unsigned int)range->vertices) >> 24)) << 16 | 0x10000000;
                        *cmd++ = (((unsigned int)range->vertices) & 0xFFFFFF) | 0x1000000;
                        *cmd++ = range->count | 0x4040000;
                    } else {
                        *cmd++ = 0x12000000 | (vfmt & 0xFFFFFF);
                        *cmd++ = (int)((((unsigned int)range->vertices) >> 24) & 0xF) << (unsigned)16 | 0x10000000;
                        *cmd++ = (((unsigned int)range->vertices) & 0xFFFFFF) | 0x1000000;
                        *cmd++ = range->count | 0x4030000;
                    }
                    range++;
                }
            }
        }
    }
    for (i = 0; i < ((ModelData *)model->data)->materialCount; i++)
        REL(unsigned int *, pack->mats[i].cmds);
}

float *Model_GetRotation(char **p, void *outArg)
{
    float *out = (float *)outArg;
    float m[16];
    sceVfpuMemcpy((unsigned int *)out, (const unsigned int *)(*p + 0x40), 0x40);
    sceVfpuMemcpy((unsigned int *)out, (const unsigned int *)m, 0x40);
    out[0] = 1.0f;
    out[5] = 1.0f;
    out[10] = 1.0f;
    return out;
}

typedef struct GetPositionB GetPositionB;

struct GetPositionB {
    char pad[0x70];
    char v[12];
};

void *Model_GetPosition(Model *model, void *out)
{
    int new_var;
    new_var = 0x40;
    sceVfpuMemcpy(
        (unsigned int *)out, (const unsigned int *)((((char *)((GetPositionB *)model->flags)) + new_var) + 0x30), 12);
    return out;
}
