#include "game/model.h"
#include "game/file_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/model_data.h"
#include "game/model_funcs.h"
#include "game/model_globals.h"
#include "game/model_parts.h"
#include "game/motion_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/psp_funcs.h"
#include "game/render_queue_globals.h"
#include "game/tex_data_funcs.h"
#include "game/tex_ref.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern char D_08ADF190[];
extern void Model_Reset(void *);
extern char TexRef_Dtor[];
extern int __vec_delete(int, int, int, void *, int, int);
int sceKernelDcacheWritebackRange(...);
extern int D_08A29930[];
}

void *Model_Ctor(void *o)
{
    Vfpu_Mat4Identity(D_08ADF190);
    Model_Reset(o);
    Model_ClearMotions((Model *)o);
    return o;
}

void Model_Dtor(Model *model, int flag)
{
    if (model) {
        Model_Unload(model);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), model);
    }
}

void Model_Unload(Model *p0)
{
    Model_ReleaseDrawLists(p0);
    if (!(((int)p0->skinMatrices) == 0)) {
        Model_FreeMemory(p0, p0->skinMatrices);
        p0->skinMatrices = (Mat4 *)(0);
    }
    if (!(((int)p0->boneMatrices) == 0)) {
        Model_FreeMemory(p0, p0->boneMatrices);
        p0->boneMatrices = (Mat4 *)(0);
    }
    if (!(((int)p0->textures) == 0)) {
        __vec_delete(((int)p0->textures), -1, 0x18, (&TexRef_Dtor), 0x1, 0);
        p0->textures = (void *)(0);
    }
    if (!(p0->tagged8 != 0)) {
        if (!(((int)p0->data) == 0)) {
            ObjFile_FindValueByKey(((int)p0->data));
            Model_DeleteTextures(p0);
            File_Free(p0->data);
            p0->data = (void *)(0);
        }
    }
}

void Model_ResetPlayback(void *arg0)
{
    long new_var;
    if ((*((int *)(((signed char *)arg0) + 4))) != 0) {
        *((signed char *)(((signed char *)arg0) + 0x1C0)) = 0;
        *((float *)(((signed char *)arg0) + 0x10C)) = 0.0f;
        *((float *)(((signed char *)arg0) + 0x14C)) = 0.0f;
        *((float *)(((signed char *)arg0) + 0x1A4)) = 0.0f;
        *((float *)(((signed char *)arg0) + 0x1B4)) = 0.0f;
        *((signed char *)(((signed char *)arg0) + 0x1C1)) = 0;
        *((signed char *)(((signed char *)arg0) + 0x1C2)) = 0;
        *((signed char *)(((signed char *)arg0) + 0x1C3)) = 0;
        *((float *)(((signed char *)arg0) + 0x128)) = 0.0f;
        *((float *)(((signed char *)arg0) + 0x12C)) = 0.0f;
        *((int **)(((signed char *)arg0) + 0x1E0)) = (int *)0xFF9B9B9B;
        new_var = 0xFF;
        *((signed char *)(((signed char *)arg0) + 0x144)) = new_var;
        *((int *)(((signed char *)arg0) + 0)) = (int)((*((int *)(((signed char *)arg0) + 0))) | 0x40);
        Model_SetMeshVisible((Model *)arg0, 0, 1);
        Model_BuildBindPose((Model *)arg0);
    }
}

void Model_Load(unsigned int *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4)
{
    unsigned int uVar1;
    unsigned int uVar2;
    unsigned int local_20;
    unsigned int new_var;
    uVar2 = 0;
    if (((param_3 ^ 0) & 0x4000) != 0) {
        uVar2 = 4;
    }
    uVar1 = (unsigned int)File_Load((const char *)param_2, uVar2, (int *)&local_20, 0xffffffff, 0, 0);
    param_1[1] = uVar1;
    new_var = *param_1;
    *param_1 = new_var | param_3;
    *((unsigned char *)(param_1 - -0x8a)) = param_4;
    Model_Relocate((Model *)param_1);
    if (((*param_1) & 2) != 0) {
        Model_CreateTextures((Model *)param_1);
    }
    Model_CreateInstanceData((Model *)param_1, param_4);
    sceKernelDcacheWritebackRange(param_1[1], local_20);
}

void Model_ClearMotions(Model *model)
{
    int i;
    model->motionCount = 0;
    for (i = 0; i < 32; i++)
        model->motions[i] = 0;
}

void *Model_NewMemoryOrFail(Model *model, unsigned int size)
{
    return Heap_NewOrFail(Heap_Get(3), size, 0x23, 0x10, D_089BE520, 0x382);
}

void *Model_NewTaggedMemoryOrFail(Model *model, unsigned int size)
{
    return Heap_NewTaggedOrFail(Heap_Get(3), size, 0x23, 0x10, D_089BE520, 0x38F);
}

void Model_FreeMemory(Model *unused, void *p)
{
    if (p)
        Heap_FreeOrFail(Heap_Get(3), p);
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
    float d = model->speed * model->speedScale;
    if (((int)model->motion)) {
        if (model->blend != 1.0f) {
            model->blend += model->blendStep;
            if (!(model->blend < 1.0f)) {
                model->blend = 1.0f;
                model->frame = model->nextFrame;
            }
        }
        model->frame += d;
    } else {
        model->frame += d;
    }
    if (!((int)model->motion))
        return;
    {
        float end = Motion_GetLength((Motion *)model->motion);
        float h, lo, cur, hi, l;
        h = model->rangeEnd;
        cur = model->frame;
        hi = end;
        lo = 0.0f;
        l = model->rangeStart;
        if (!(h < 0.0f))
            hi = h;
        if (!(l < 0.0f))
            lo = l;
        if (model->loop) {
            if (cur > hi) {
                model->frame = lo;
                cur = lo;
            }
            if (cur < lo)
                model->frame = hi;
        } else {
            if (cur > hi)
                model->frame = hi;
        }
    }
}

struct O {
    char p[0x130];
    float (*bones)[16];
};

void Model_SetBoneMatrices(void *o, unsigned char rec, int *idx, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        float *m = ((O *)o)->bones[idx[i]];
        if (rec) {
            int *c = (int *)*g_RenderQueue;
            c[0] = 0xB;
            c[1] = i;
            sceVfpuMemcpy((unsigned int *)(c + 4), (const unsigned int *)m, 0x40);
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

int Model_GetSkinMatrix(Model *p0, int p1)
{
    if (p1 < 0) {
        return 0;
    }
    return (((int)p0->skinMatrices) + (p1 << 6));
}

struct E64 {
    int w[16];
};

void *Model_GetBoneMatrix(Model *model, int i)
{
    if (i < 0)
        return 0;
    return &((E64 *)model->boneMatrices)[i];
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

void Model_SetScale(Model *model, float f)
{
    model->scale = f;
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

struct S {
    int a;
    int modelData;
};

void Model_InitFrom(Model *model, Model *sArg, unsigned int fl, unsigned char b)
{
    S *s = (S *)sArg;
    model->tagged8 = 1;
    model->data = (void *)(s->modelData);
    model->flags |= fl;
    Model_CreateInstanceData(model, b);
}

char *Model_FindMesh(int param_1, char *param_2)
{
    int iVar1;
    char *__s1;
    int iVar2;
    int iVar3;

    iVar1 = *(int *)(param_1 + 4);
    if (iVar1 != 0) {
        iVar3 = 0;
        iVar2 = 0;
        if (iVar3 < *(int *)(iVar1 + 0x18)) {
            do {
                __s1 = (char *)(*(int *)(iVar1 + 0x1c) + iVar2);
                iVar1 = strcmp(__s1, param_2);
                if (iVar1 == 0) {
                    return __s1;
                }
                iVar1 = *(int *)(param_1 + 4);
                iVar3 = iVar3 + 1;
                iVar2 = iVar2 + 0x38;
            } while (iVar3 < *(int *)(iVar1 + 0x18));
        }
    }
    return (char *)0x0;
}

void Model_ShowMesh(Model *model, const char *name, unsigned char show)
{
    struct ModelMesh *mesh = 0;
    int i;
    if (((struct ModelData *)model->data) == 0)
        return;
    if (model->flags & 0x20) {
        Model_SetPartVisibleByName(model, name, show);
        return;
    }
    for (i = 0; i < ((struct ModelData *)model->data)->meshCount; i++) {
        mesh = &((struct ModelData *)model->data)->meshes[i];
        if (!name || strcmp(mesh->name, name) == 0) {
            if (!show)
                mesh->flags |= 1;
            else
                mesh->flags &= ~1;
        }
    }
}

void Model_SetMeshVisible(Model *model, int i, unsigned char on)
{
    struct ModelData *data = (ModelData *)model->data;
    if (!data || i >= data->meshCount || i < 0)
        return;
    if (model->flags & 0x20) {
        Model_SetPartVisible(model, i, on);
        return;
    }
    if (!on)
        ((struct ModelMesh *)data->meshes)[i].flags |= 1;
    else
        ((struct ModelMesh *)data->meshes)[i].flags &= ~1;
}

void Model_SetFlags(Model *model, unsigned int m)
{
    model->flags |= m;
}

void Model_ClearFlags(Model *model, unsigned int m)
{
    model->flags &= ~m;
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

void Model_SetRootMode(Model *model, int v)
{
    model->rootMode = v;
}

int Model_GetVertexFormat(Model *model, int b, int i)
{
    return D_08A29930[i];
}

void Model_RebuildBonesPruned(void *arg0, int arg1, int arg2, int arg3)
{
    int temp_v0;

    if ((*(int *)((char *)arg0 + 4)) != 0) {
        temp_v0 = (int)Model_GetBoneById((Model *)arg0, arg1);
        if ((temp_v0 != 0) && (Model_FindBoneByName((Model *)arg0, (const char *)temp_v0) >= 0)) {
            Model_RebuildBoneTreePruned(arg0, arg1, (int *)arg2, arg3);
        }
    }
}

void Model_RebuildBonesSkipping(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    int iVar1;
    if ((((*((int *)(param_1 + 4))) != 0) &&
            ((iVar1 = (int)Model_GetBoneById((Model *)param_1, param_2), iVar1 != 0))) &&
        ((iVar1 = Model_FindBoneByName((Model *)param_1, (const char *)iVar1), ((-1) + 1) <= iVar1))) {
        Model_RebuildBoneTreeSkipping((void *)param_1, param_2, (int *)param_3, param_4, 0);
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
            ModelBone *c = Model_GetBone((Model *)m, bone->child);
            if (c) {
                VISIT(c, i)
            }
        }
        found = false;
        bone = Model_GetBone((Model *)m, ((int)bone->nextSibling));
        if (bone) {
            VISIT(bone, j)
        }
        found = false;
    }
}

typedef struct List {
    int n;
    ModelBone *ent;
} List;

typedef struct Hit {
    ModelBone *e;
    int i;
} Hit;

int Model_FindChildBones(Model *model, ModelBone *modelBone, void *out, int *cnt)
{
    List *list;
    ModelBone *ents;
    int n, i;
    *cnt = 0;
    list = (List *)model->data;
    ents = list->ent;
    n = list->n;
    if (ents == 0)
        return 0;
    if (n <= 0 || n >= 0x100)
        return 0;
    for (i = 0; i < n; i++) {
        if (ents[i].parent >= 0 && ents[ents[i].parent].id == modelBone->id) {
            ((Hit *)out)[*cnt].e = &ents[i];
            ((Hit *)out)[*cnt].i = i;
            (*cnt)++;
        }
    }
    return *cnt > 0;
}

Vec3 Model_GetBoneOffset(Model *model, int idx)
{
    Vec3 r;
    r.x = 0.0f;
    r.y = 0.0f;
    r.z = 0.0f;
    if (!((ModelData *)model->data) || idx < 0 || idx >= ((ModelData *)model->data)->boneCount ||
        !((Model *)model->baseModel))
        return r;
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
                r = *(Vec3 *)&t;
                return r;
            }
        }
    }
    return r;
}

#define Rel(v, a) ((v) ? (v) + (int)(a) : 0)

struct C3 {
    int p[2];
    int vertices;
};

struct B3 {
    int n;
    int p[2];
    int parameter, ranges;
};

struct A3 {
    int p[2];
    int n;
    int batches;
};

struct G3 {
    char p[32];
    int n;
    int bone;
    int groups;
    char q[12];
};

struct Ent {
    char p[164];
    int child;
    int sibling;
    char q[48];
    int flags;
    char r[4];
    int nextSibling;
    char s[8];
};

struct Tex {
    char p[48];
};

struct RelocateHit {
    Ent *e;
    int id;
};

struct HS {
    int cnt;
    RelocateHit h[256];
};

void Model_Relocate(Model *model)
{
    if (((ModelData *)model->data)->flags & 2)
        return;
    ((ModelData *)model->data)->materials = (ModelMaterial *)(Rel(
        ((int)((ModelData *)model->data)->materials), ((int *)&((ModelData *)model->data)->materials)));
    ((ModelData *)model->data)->bones =
        (ModelBone *)(Rel(((int)((ModelData *)model->data)->bones), ((int *)&((ModelData *)model->data)->bones)));
    ((ModelData *)model->data)->textures = (ModelTexture *)(Rel(
        ((int)((ModelData *)model->data)->textures), ((int *)&((ModelData *)model->data)->textures)));
    {
        Ent *entry = (Ent *)((int)((ModelData *)model->data)->bones);
        for (int i = 0; i < ((ModelData *)model->data)->boneCount; i++, entry++) {
            if (entry->flags & 2)
                entry->sibling = Rel(entry->sibling, &entry->sibling);
        }
    }
    Tex *texture = (Tex *)((int)((ModelData *)model->data)->textures);
    for (int i = 0; i < ((ModelData *)model->data)->textureCount; i++)
        TexData_Relocate(&texture[i]);
    ((ModelData *)model->data)->meshes =
        (ModelMesh *)(Rel(((int)((ModelData *)model->data)->meshes), ((int *)&((ModelData *)model->data)->meshes)));
    G3 *g = (G3 *)((int)((ModelData *)model->data)->meshes);
    for (int i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        g[i].groups = Rel(g[i].groups, &g[i].groups);
        A3 *groups = (A3 *)g[i].groups;
        for (int j = 0; j < g[i].n; j++) {
            groups[j].batches = Rel(groups[j].batches, &groups[j].batches);
            B3 *batches = (B3 *)groups[j].batches;
            for (int k = 0; k < groups[j].n; k++) {
                batches[k].parameter = Rel(batches[k].parameter, &batches[k].parameter);
                batches[k].ranges = Rel(batches[k].ranges, &batches[k].ranges);
                C3 *ranges = (C3 *)batches[k].ranges;
                for (int m = 0; m < batches[k].n; m++)
                    ranges[m].vertices = Rel(ranges[m].vertices, &ranges[m].vertices);
            }
        }
    }
    if (((ModelData *)model->data)->flags & 1) {
        ((ModelData *)model->data)->drawPack =
            (void *)(Rel(((int)((ModelData *)model->data)->drawPack), ((int *)&((ModelData *)model->data)->drawPack)));
        Model_RelocateMorph(model);
    }
    {
        Ent *entry = (Ent *)((int)((ModelData *)model->data)->bones);
        for (int i = 0; i < ((ModelData *)model->data)->boneCount; i++, entry++)
            entry->nextSibling = -1;
    }
    Ent *entry;
    HS q;
    q.cnt = 0;
    for (int i = 0; i < 256; i++) {
        q.h[i].e = 0;
        q.h[i].id = -1;
    }
    entry = (Ent *)((int)((ModelData *)model->data)->bones);
    for (int i = 0; i < ((ModelData *)model->data)->boneCount; i++, entry++) {
        if (Model_FindChildBones(model, (ModelBone *)entry, q.h, &q.cnt) == 1) {
            if (i != q.h[0].id)
                entry->child = q.h[0].id;
            for (int j = 0; j < q.cnt - 1; j++)
                q.h[j].e->nextSibling = q.h[j + 1].id;
        }
    }
    ((ModelData *)model->data)->flags |= 2;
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
                if (!(flags & 1)) {
                    *cmd++ = 0x10000000 | ((((unsigned int)((ModelPartCmds *)model->parts)[i].end) >> 24) & 0xF) << 16;
                    *cmd = 0x08000000 | (((unsigned int)((ModelPartCmds *)model->parts)[i].end) & 0xFFFFFF);
                    sceKernelDcacheWritebackRange(((ModelPartCmds *)model->parts)[i].commands, 8);
                    ((ModelPartCmds *)model->parts)[i].flags |= 1;
                }
            } else {
                if (flags & 1) {
                    *cmd++ = 0x10000000 | ((((unsigned int)cmd + 8) >> 24) & 0xF) << 16;
                    *cmd = 0x08000000 | (((unsigned int)((ModelPartCmds *)model->parts)[i].commands + 8) & 0xFFFFFF);
                    sceKernelDcacheWritebackRange(((ModelPartCmds *)model->parts)[i].commands, 8);
                    ((ModelPartCmds *)model->parts)[i].flags &= ~1;
                }
            }
        }
    }
}

void Model_SetPartVisible(Model *model, int i, unsigned char on)
{
    unsigned int *cmd = ((ModelPartCmds *)model->parts)[i].commands;
    unsigned int flags = ((ModelPartCmds *)model->parts)[i].flags;
    if (!on) {
        if (!(flags & 1)) {
            *cmd++ = 0x10000000 | ((((unsigned int)((ModelPartCmds *)model->parts)[i].end) >> 24) & 0xF) << 16;
            *cmd = 0x08000000 | (((unsigned int)((ModelPartCmds *)model->parts)[i].end) & 0xFFFFFF);
            sceKernelDcacheWritebackRange(((ModelPartCmds *)model->parts)[i].commands, 8);
            ((ModelPartCmds *)model->parts)[i].flags |= 1;
        }
    } else {
        if (flags & 1) {
            *cmd++ = 0x10000000 | ((((unsigned int)cmd + 8) >> 24) & 0xF) << 16;
            *cmd = 0x08000000 | (((unsigned int)((ModelPartCmds *)model->parts)[i].commands + 8) & 0xFFFFFF);
            sceKernelDcacheWritebackRange(((ModelPartCmds *)model->parts)[i].commands, 8);
            ((ModelPartCmds *)model->parts)[i].flags &= ~1;
        }
    }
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

typedef struct B B;

struct B {
    char pad[0x70];
    char v[12];
};

void *Model_GetPosition(Model *model, void *dst)
{
    int new_var;
    new_var = 0x40;
    sceVfpuMemcpy((unsigned int *)dst, (const unsigned int *)((((char *)((B *)model->flags)) + new_var) + 0x30), 12);
    return dst;
}
