#include "game/chara_anim_paks_globals.h"
#include "game/color_anim_funcs.h"
#include "game/heap3_funcs.h"
#include "game/libc_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/mem_funcs.h"
#include "game/model.h"
#include "game/model_clip_funcs.h"
#include "game/model_data.h"
#include "game/model_funcs.h"
#include "game/model_parts.h"
#include "game/palette.h"
#include "game/palette_funcs.h"
#include "game/psp_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/tex_ref_funcs.h"
#include "game/texture.h"
#include "game/uv_anim_data_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"

extern "C" {
void sceKernelDcacheWritebackRange(void *, int);
}

void Model_SetUvAnim(Model *model, int *v)
{
    model->uvAnim = v;
}

void Model_SetColorAnim(Model *model, int v)
{
    model->colorAnim = (void *)(v);
}

void Model_SetMaterialAnim(Model *model, MaterialAnim *v)
{
    model->materialAnim = (void *)(v);
}

int Model_FindMaterialIndex(Model *model, const char *name)
{
    int r = -1;
    int i;
    if (((ModelData *)model->data) && ((ModelData *)model->data)->materials) {
        for (i = 0; i < ((ModelData *)model->data)->materialCount; i++) {
            if (strcmp(((ModelData *)model->data)->materials[i].name, name) == 0) {
                r = i;
                break;
            }
        }
    }
    return r;
}

void Model_UpdateAnims(Model *model)
{
    if (!model->motionPaused)
        Model_UpdateMotion(model);
    if (model->uvAnim && !model->uvPaused) {
        model->uvTime += model->uvSpeed * model->uvSpeedScale;
        if (UvAnimData_GetLength((UvAnimData *)model->uvAnim) < model->uvTime)
            model->uvTime = 0.0f;
    }
    if (model->colorAnim && !model->colorPaused) {
        model->colorTime += model->colorSpeed * model->colorSpeedScale;
        if (ColorAnim_GetLength((ColorAnim *)model->colorAnim) < model->colorTime)
            model->colorTime = 0.0f;
    }
    Model_UpdateMaterialAnim(model);
}

void Model_UpdateTweens(Model *model)
{
    if (model->flags & 0x20) {
        Model_UpdateBoneTweens(model);
        Model_UpdateMaterialTweens(model);
    }
}

void Model_UpdateMaterialAnim(Model *model)
{
    float len;
    if (model->materialAnim && !model->materialPaused) {
        model->materialTime += model->materialSpeed * model->materialSpeedScale;
        len = MaterialAnim_GetLength((MaterialAnim *)model->materialAnim);
        if (len < model->materialTime) {
            if (!MaterialAnim_HasFlag((MaterialAnim *)model->materialAnim, (unsigned int)D_089BE5A8))
                len = 0.0f;
            model->materialTime = len;
        }
    }
}

void Model_Draw(Model *model)
{
    if (model->flags & 0x20)
        Model_DrawSorted(model);
    else
        Model_DrawMeshes(model);
}

void Model_CopyAnims(Model *model, Model *model2)
{
    memcpy(model->motions, model2->motions, 0x80);
    model->motionCount = model2->motionCount;
    model->uvAnim = model2->uvAnim;
    model->colorAnim = model2->colorAnim;
    model->materialAnim = model2->materialAnim;
}

int Model_FindTexture(void *o, int arg1)
{
    return Model_GetTexture((Model *)o, Model_FindTextureIndex((Model *)o, (const char *)arg1));
}

int Model_FindTextureLike(Model *model, const char *arg1)
{
    return Model_GetTexture(model, Model_FindTextureIndexLike(model, arg1));
}

int Model_GetTexture(Model *model, int i)
{
    int r = 0;
    if (((ModelData *)model->data) && i >= 0 && i < ((ModelData *)model->data)->textureCount)
        r = (int)TexRef_GetTexture(&((TexRef *)model->textures)[i]);
    return r;
}

int Model_GetTextureAt(Model *model, int i)
{
    int r = 0;
    if (((ModelData *)model->data) && i >= 0 && i < ((ModelData *)model->data)->textureCount)
        r = (int)TexRef_GetTexture(&((TexRef *)model->textures)[i]);
    return r;
}

int Model_GetTextureCount(Model *model)
{
    int r = 0;
    if (((ModelData *)model->data))
        r = ((ModelData *)model->data)->textureCount;
    return r;
}

int Model_FindTextureIndexLike(Model *model, const char *s)
{
    int i, n;
    if (((struct ModelData *)model->data)) {
        n = ((struct ModelData *)model->data)->textureCount;
        for (i = 0; i < n; i++) {
            struct ModelTexture *texture = &((struct ModelData *)model->data)->textures[i];
            if (texture && strstr(texture->name, s))
                return i;
        }
    }
    return -1;
}

int Model_FindTextureIndex(Model *model, const char *s)
{
    int i, n;
    if (((struct ModelData *)model->data)) {
        n = ((struct ModelData *)model->data)->textureCount;
        for (i = 0; i < n; i++) {
            struct ModelTexture *texture = &((struct ModelData *)model->data)->textures[i];
            if (texture && strcmp(texture->name, s) == 0)
                return i;
        }
    }
    return -1;
}

void Model_ReplaceTexture(Model *model, char *s, TexRef *texRef)
{
    int i, j;
    if (((ModelData *)model->data) && s && texRef) {
        for (i = 0; i < ((ModelData *)model->data)->textureCount; i++) {
            if (strstr(((struct ModelTexture *)((ModelData *)model->data)->textures)[i].name, s)) {
                TexRef_SetTexture((TexRef *)(((char *)model->textures) + i * 0x18), texRef->texture);
                for (j = 0; j < ((ModelData *)model->data)->materialCount; j++) {
                    if (((struct ModelMaterial *)((ModelData *)model->data)->materials)[j].texture == i)
                        ((ModelMaterialCmds *)model->materials)[j].flags |= 4;
                }
            }
        }
    }
}

void Model_RestoreTexture(Model *model, char *s)
{
    int i, j;
    if (((ModelData *)model->data)) {
        for (i = 0; i < ((ModelData *)model->data)->textureCount; i++) {
            if (strstr(((struct ModelTexture *)((ModelData *)model->data)->textures)[i].name, s) &&
                ((struct ModelTexture *)((ModelData *)model->data)->textures)[i].texture) {
                if ((((ModelData *)model->data)->flags & 4) == 0) {
                    TexRef_SetTexture((TexRef *)(((char *)model->textures) + i * 0x18),
                        ((struct ModelTexture *)((ModelData *)model->data)->textures)[i].texture);
                } else {
                    void *p = ((ModelData *)model->data)->textureResources[i];
                    if (p)
                        TexRef_SetTexture((TexRef *)(((char *)model->textures) + i * 0x18), p);
                    else
                        TexRef_SetTexture((TexRef *)(((char *)model->textures) + i * 0x18),
                            ((struct ModelTexture *)((ModelData *)model->data)->textures)[i].texture);
                }
                for (j = 0; j < ((ModelData *)model->data)->materialCount; j++) {
                    if (((struct ModelMaterial *)((ModelData *)model->data)->materials)[j].texture == i)
                        ((ModelMaterialCmds *)model->materials)[j].flags |= 4;
                }
            }
        }
    }
}

void Model_SetMaterialAlpha(Model *model, int i, unsigned char v)
{
    if (((ModelData *)model->data) && ((ModelMaterialCmds *)model->materials) && i >= 0 &&
        i < ((ModelData *)model->data)->materialCount)
        ((ModelMaterialCmds *)model->materials)[i].alpha = v;
}

void Model_SetMaterialAlphaByName(Model *model, int id, unsigned char v)
{
    Model_SetMaterialAlpha(model, Model_FindMaterialIndex(model, (const char *)id), v);
}

struct Holder {
    int c, b, i, size;

    Holder() {}

    Holder &Size(int s)
    {
        size = s;
        return *this;
    }

    Holder &Loop(int i_, int b_, int c_)
    {
        i = i_;
        b = b_;
        c = c_;
        return *this;
    }
};

inline void *Clear(int *q, unsigned size)
{
    int *a = q;
    unsigned n = size;
    return memset(a, 0, n);
}

void Model_CreateTextures(Model *model)
{
    Holder h;
    ModelData *data = ((ModelData *)model->data);
    if (data && !((int *)data->textureResources)) {
        int c;
        int *q;
        c = data->textureCount * 4;
        if (model->useTaggedHeap) {
            h.Size(c);
            int *p = (int *)Model_NewTaggedMemoryOrFail(model, c);
            data = ((ModelData *)model->data);
            c = h.size;
            data->textureResources = (void **)(p);
            data = ((ModelData *)model->data);
            q = ((int *)data->textureResources);
        } else {
            h.Size(c);
            int *p = (int *)Model_NewMemoryOrFail(model, c);
            data = ((ModelData *)model->data);
            c = h.size;
            data->textureResources = (void **)(p);
            data = ((ModelData *)model->data);
            q = ((int *)data->textureResources);
        }
        if (q) {
            Clear(q, c);
            data = ((ModelData *)model->data);
        }
        int i;
        int b;
        int r;
        i = 0;
        if (i < data->textureCount) {
            b = 0;
            c = 0;
            do {
                r = ((int)((ModelTexture *)((char *)data->textures + b))->texture);
                if (r && !*(int *)((char *)((int *)data->textureResources) + c)) {
                    h.Loop(i, b, c);
                    int v = (int)TexBank_CreateResource((Texture *)r);
                    data = ((ModelData *)model->data);
                    c = h.c;
                    *(int *)((char *)((int *)data->textureResources) + c) = v;
                    data = ((ModelData *)model->data);
                    b = h.b;
                    i = h.i;
                }
                i++;
                b += 0x30;
                c += 4;
            } while (i < data->textureCount);
        }
        data->flags |= 4;
    }
}

void Model_DeleteTextures(Model *model)
{
    int i;
    if (((ModelData *)model->data) && ((ModelData *)model->data)->textureResources) {
        for (i = 0; i < ((ModelData *)model->data)->textureCount; i++) {
            void *e = ((ModelData *)model->data)->textureResources[i];
            if (e) {
                TexBank_DeleteResource((Texture *)e);
                ((ModelData *)model->data)->textureResources[i] = 0;
            }
        }
        Model_FreeMemory(model, ((ModelData *)model->data)->textureResources);
        ((ModelData *)model->data)->textureResources = 0;
        ((ModelData *)model->data)->flags &= ~4;
    }
}

void Model_SetUvAnimSpeed(Model *model, float f)
{
    model->uvSpeedScale = f;
}

void Model_SetColorAnimSpeed(Model *model, float f)
{
    model->colorSpeedScale = f;
}

void Model_SetMaterialAnimSpeed(Model *model, float f)
{
    model->materialSpeedScale = f;
}

struct E24 {
    int a, b, c;
    void *palette;
    int d, e;
};

int Model_GetPaletteKind(Model *model, int i)
{
    int r = -1;
    E24 *e = (E24 *)Model_GetTextureAt(model, i);
    if (e)
        r = Palette_GetKind((Palette *)e->palette);
    return r;
}

int Model_GetPaletteFormat(Model *model, int i)
{
    int r = -1;
    E24 *e = (E24 *)Model_GetTextureAt(model, i);
    if (e)
        r = Palette_GetFormat((Palette *)e->palette);
    return r;
}

void Model_MakePaletteGray(Model *model, int i)
{
    int n = Model_GetTextureCount(model);
    if (i >= 0 && i < n) {
        Texture *texture = (Texture *)Model_GetTexture(model, i);
        if (texture && ((Palette *)texture->palette)) {
            int a = Model_GetPaletteKind(model, i);
            Palette_ToGray(
                (void *)a, (void *)Model_GetPaletteFormat(model, i), (*(int *)&((Palette *)texture->palette)->colors));
        }
    }
}

void Model_MakePaletteSepia(Model *model, int i)
{
    int n = Model_GetTextureCount(model);
    if (i >= 0 && i < n) {
        Texture *texture = (Texture *)Model_GetTexture(model, i);
        if (texture && ((Palette *)texture->palette)) {
            int a = Model_GetPaletteKind(model, i);
            Palette_ToSepia(a, Model_GetPaletteFormat(model, i), (*(int *)&((Palette *)texture->palette)->colors));
        }
    }
}

void Model_SetFog(Model *model, float a, float b, int c)
{
    model->fogNear = a;
    model->fogFar = b;
    model->fogColor = c;
}

int Model_GetTexCmdCount(Model *model, int i)
{
    int n = 0;
    int j = ((ModelData *)model->data)->materials[i].texture;
    if (j != -1)
        n = TexRef_GetClutCmdCount(&((TexRef *)model->textures)[j]) + 7;
    return n + 1;
}

typedef struct StateCmd {
    int op;
    int state;
    unsigned char on;
} StateCmd;

typedef struct FogCmd {
    int op;
    int color;
    float fogNear;
    float fogFar;
} FogCmd;

typedef struct CallCmd {
    int op;
    int list;
} CallCmd;

static inline void PutFog(float n, float f, int color)
{
    FogCmd *cmd = (FogCmd *)*g_RenderQueue;
    cmd->op = 4;
    cmd->color = color;
    cmd->fogNear = n;
    cmd->fogFar = f;
    *g_RenderQueue += 0x10;
    *(int *)*g_RenderQueue = 0;
}

static inline void PutState(int state, unsigned char on)
{
    StateCmd *cmd = (StateCmd *)*g_RenderQueue;
    cmd->op = 0xA;
    cmd->state = state;
    cmd->on = on;
    *g_RenderQueue += 0xC;
    *(int *)*g_RenderQueue = 0;
}

static inline void PutCall(int list)
{
    CallCmd *cmd = (CallCmd *)*g_RenderQueue;
    cmd->op = 0x1E;
    cmd->list = list;
    *g_RenderQueue += 8;
    *(int *)*g_RenderQueue = 0;
}

void Model_DrawSorted(Model *model)
{
    int *c;
    if (!(model->flags & 0x8000) || !ModelClip_Draw(model)) {
        if (!(model->flags & 0x100))
            Model_UpdateDrawLists(model);
        if (!(model->flags & 0x18)) {
            Model_QueueDraw(model);
        } else if (model->alpha != 0xFF) {
            RenderQueue_Select(1);
            if (model->flags & 0x10000) {
                PutState(7, 1);
                PutFog(model->fogNear, model->fogFar, model->fogColor);
            }
            c = (int *)*g_RenderQueue;
            c[0] = 0x12;
            sceVfpuMemcpy((unsigned int *)(c + 4), (const unsigned int *)model->matrix.m, 0x40);
            *g_RenderQueue += 0x50;
            *(int *)*g_RenderQueue = 0;
            PutCall(((int)model->partBuffer));
            c = (int *)*g_RenderQueue;
            c[0] = 0x13;
            *g_RenderQueue += 4;
            *(int *)*g_RenderQueue = 0;
        } else {
            sceGuSetMatrix(2, model->matrix.m);
            sceGuCallMode(0);
            sceGuCallList(model->partBuffer);
        }
    }
}

struct CmdBuf {
    unsigned int *cur;
};

void Model_QueueDraw(Model *a0)
{
    int i;
    unsigned int *p;
    RenderQueue_Select(1);
    p = ((CmdBuf *)g_RenderQueue)->cur;
    *p = 0x12;
    sceVfpuMemcpy(p + 4, (const unsigned int *)a0->matrix.m, 0x40);
    ((CmdBuf *)g_RenderQueue)->cur += 0x14;
    *((CmdBuf *)g_RenderQueue)->cur = 0;
    sceGuSetMatrix(2, a0->matrix.m);
    sceGuCallMode(0);
    for (i = 0; i < ((ModelData *)a0->data)->meshCount; i++) {
        struct ModelMesh *sub = &((ModelData *)a0->data)->meshes[i];
        int j;
        int flag = 0;
        void *dl;
        for (j = 0; j < sub->count; j++) {
            struct MeshGroup *group = &sub->groups[j];
            if (group->material != -1 && (((ModelMaterialCmds *)a0->materials)[group->material].flags & 3)) {
                flag = 1;
                break;
            }
        }
        dl = ((void *)((ModelPartCmds *)a0->parts)[i].commands);
        if (flag) {
            unsigned int *q = ((CmdBuf *)g_RenderQueue)->cur;
            q[0] = 0x1E;
            q[1] = (unsigned int)dl;
            ((CmdBuf *)g_RenderQueue)->cur += 2;
            *((CmdBuf *)g_RenderQueue)->cur = 0;
        } else {
            sceGuCallList(dl);
        }
    }
    *((CmdBuf *)g_RenderQueue)->cur = 0x13;
    ((CmdBuf *)g_RenderQueue)->cur += 1;
    *((CmdBuf *)g_RenderQueue)->cur = 0;
}

void Model_DrawLists(Model *model)
{
    int i;
    if (model->flags & 0x8000) {
        if (ModelClip_Draw(model))
            return;
    }
    if (!(model->flags & 0x100))
        Model_UpdateDrawLists(model);
    sceGuCallMode(0);
    if (!(model->flags & 0x18)) {
        for (i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
            sceGuCallList(((ModelPartCmds *)model->parts)[i].commands);
        }
    } else {
        sceGuSetMatrix(2, model->matrix.m);
        sceGuCallList(model->partBuffer);
    }
}

int Model_GetMaterialCmdCount(Model *model, int i)
{
    int j = ((struct ModelData *)model->data)->materials[i].texture;
    int n = 9;
    if (j != -1) {
        n = TexRef_GetClutCmdCount(&((struct TexRef *)model->textures)[j]) + 14;
        n += 2;
        return n + 1;
    }
    return n;
}

void Model_ReleaseDrawLists(Model *p0)
{
    if (!(((int)p0->materialBuffer) == 0)) {
        Mem_FreeHeap3(p0->materialBuffer);
        p0->materialBuffer = (void *)(0);
    }
    if (!(((int)p0->materials) == 0)) {
        Model_FreeMaterialTweens(p0);
        Mem_FreeHeap3(p0->materials);
        p0->materials = (void *)(0);
    }
    if (!(((int)p0->bones) == 0)) {
        Mem_FreeHeap3(p0->bones);
        p0->bones = (void *)(0);
    }
    if (!(((int)p0->boneBuffer) == 0)) {
        Mem_FreeHeap3(p0->boneBuffer);
        p0->boneBuffer = (void *)(0);
    }
    if (!(((int)p0->partBuffer) == 0)) {
        Mem_FreeHeap3(p0->partBuffer);
        p0->partBuffer = (void *)(0);
    }
    if (!(((int)p0->parts) == 0)) {
        Model_FreeBoneTweens(p0);
        Mem_FreeHeap3(p0->parts);
        p0->parts = (void *)(0);
    }
    p0->flags = (p0->flags & -33);
}

void Model_FreeBoneTweens(Model *model)
{
    if (((ModelPartCmds *)model->parts)) {
        if (((ModelData *)model->data)) {
            for (int i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
                if (((ModelPartCmds *)model->parts)[i].tweens) {
                    Mem_Free(((ModelPartCmds *)model->parts)[i].tweens);
                    ((ModelPartCmds *)model->parts)[i].tweens = 0;
                }
            }
        }
        model->flags &= ~0x200;
    }
}

void Model_FreeMaterialTweens(Model *model)
{
    if (((ModelMaterialCmds *)model->materials)) {
        if (((ModelData *)model->data)) {
            for (int i = 0; i < ((ModelData *)model->data)->materialCount; i++) {
                if (((ModelMaterialCmds *)model->materials)[i].tween) {
                    Mem_Free(((ModelMaterialCmds *)model->materials)[i].tween);
                    ((ModelMaterialCmds *)model->materials)[i].tween = 0;
                }
            }
        }
        model->flags &= ~0x400;
    }
}

struct Node {
    int f0;
    char pad0[0xC];
    int positionMode;
    char pad1[0x3C];
    Pos3W position;
    int scaleMode;
    char pad2[0x3C];
    Pos3W scale;
    int rotationMode;
    char pad3[0x3C];
    Pos3W rotation;

    Node() {}

    static void *operator new(unsigned int n) { return Mem_New(n); }

    static void *operator new(unsigned int n, int a) { return Heap3_NewTagged(n, a); }
};

Node *Model_GetBoneTween(Model *model, const char *name)
{
    Node *res = 0;
    int i;
    if (!((ModelPartCmds *)model->parts))
        return 0;
    for (i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        char buf[0x21];
        ModelMesh *mesh = &((ModelData *)model->data)->meshes[i];
        memset(buf, 0, 0x21);
        memcpy(buf, mesh->name, 0x20);
        if (strcmp(buf, name) == 0) {
            res = ((Node *)((ModelPartCmds *)model->parts)[i].tweens);
            break;
        }
    }
    if (i == ((ModelData *)model->data)->meshCount)
        return 0;
    if (!res) {
        if (model->useTaggedHeap) {
            ((ModelPartCmds *)model->parts)[i].tweens = (BoneTweens *)(new (1) Node);
        } else {
            ((ModelPartCmds *)model->parts)[i].tweens = (BoneTweens *)(new Node);
        }
        res = ((Node *)((ModelPartCmds *)model->parts)[i].tweens);
        res->f0 = 0;
        res->position = Pos3W(0.0f, 0.0f, 0.0f);
        res->positionMode = 0;
        res->rotation = Pos3W(0.0f, 0.0f, 0.0f);
        res->rotationMode = 0;
        res->scale = Pos3W(1.0f, 1.0f, 1.0f);
        res->scaleMode = 0;
    }
    return res;
}

void Model_StartBoneTween(Model *model, int a1, int idx, int a3, int a4, Vec3W *v1, Vec3W *v2, Vec3W *v3)
{
    struct BoneTween *slot = 0;
    struct BoneTweens *boneTweens;
    if (idx < 0 || idx >= 3)
        return;
    boneTweens = (BoneTweens *)Model_GetBoneTween(model, (const char *)a1);
    if (!boneTweens)
        return;
    switch (idx) {
    case 0:
        slot = &boneTweens->position;
        break;
    case 1:
        slot = &boneTweens->scale;
        break;
    case 2:
        slot = &boneTweens->rotation;
        break;
    }
    slot->mode = a3;
    slot->time = 0;
    slot->duration = a4;
    slot->from = *v1;
    slot->to = *v2;
    slot->step = *v3;
    slot->current = slot->from;
    model->flags |= 0x200;
}

typedef struct O {
    char p0[0x10];
    int a;
    int b;
    int c;
    char p1c[4];
    Vec2W d;
    Vec2W e;
    Vec2W f;
    Vec2W g;
    float s;
    float t;
    float u;
    float v;
} O;

void Model_StartUvTween(int p, int q, int a, int c, Vec2W *e, Vec2W *f, Vec2W *g, float s, float t, float u)
{
    O *o = (O *)Model_GetMaterialTween((Model *)p, (const char *)q);
    if (o) {
        o->a = a;
        o->b = 0;
        o->c = c;
        o->e = *e;
        o->f = *f;
        o->g = *g;
        o->d = o->e;
        o->s = s;
        o->t = t;
        o->u = u;
        o->v = s;
    }
}

struct S1;

struct S1 {
    char pad0[0x80];
    int mode;
    int time;
    int duration;
    int current;
    int from;
    int to;
    int step;
};

void Model_StartColorTween(int p0, int p1, int p2, int p3, int p4, int p5, int p6)
{
    S1 *r0 = (S1 *)Model_GetMaterialTween((Model *)p0, (const char *)p1);
    if (r0 == 0) {
        return;
    }
    r0->mode = p2;
    r0->time = 0;
    r0->duration = p3;
    r0->from = p4;
    r0->to = p5;
    r0->step = p6;
    r0->current = p4;
}

void Model_EnableMaterialTween(Model *model, const char *name)
{
    char buf[0x21];
    int i;
    int v = 0;
    for (i = 0; i < ((ModelData *)model->data)->materialCount; i++) {
        const char *src = ((ModelData *)model->data)->materials[i].name;
        memset(buf, 0, 0x21);
        memcpy(buf, src, 0x20);
        if (strcmp(buf, name) == 0) {
            v = (int)(((ModelMaterialCmds *)model->materials)[i].tween);
            break;
        }
    }
    if (v)
        model->flags |= 0x400;
}

typedef unsigned int u32;

struct MatList {
    u32 *cmds;
    int f4;
};

struct Pack {
    ModelBoneSet *sets;
    int numSets;
    int size;
    u32 ****prims;
    MatList *mats;
};

union Bits {
    float f;
    u32 u;
};

#define CMD(op, v) ((u32)(op) << 24 | (v))
#define PUTF(p, op, v)                                                                                                 \
    {                                                                                                                  \
        Bits b;                                                                                                        \
        b.f = v;                                                                                                       \
        *p++ = b.u >> 8 | (op) << 24;                                                                                  \
    }
#define PUTM(p, op)                                                                                                    \
    PUTF(p, op, m.m[0][0])                                                                                             \
    PUTF(p, op, m.m[0][1])                                                                                             \
    PUTF(p, op, m.m[0][2])                                                                                             \
    PUTF(p, op, m.m[1][0])                                                                                             \
    PUTF(p, op, m.m[1][1])                                                                                             \
    PUTF(p, op, m.m[1][2]) PUTF(p, op, m.m[2][0]) PUTF(p, op, m.m[2][1]) PUTF(p, op, m.m[2][2]) PUTF(p, op, m.m[3][0]) \
        PUTF(p, op, m.m[3][1]) PUTF(p, op, m.m[3][2])
#define PUTADR(p, op, a)                                                                                               \
    {                                                                                                                  \
        *p++ = ((u32)(a) >> 24 & 0xF) << 16 | 0x10000000;                                                              \
        *p++ = ((u32)(a) & 0xFFFFFF) | (op) << 24;                                                                     \
    }
#define CALL(p, a) PUTADR(p, 0xA, a)

int Model_BuildDrawLists(Model *model)
{
    Pack *pack = ((Pack *)((ModelData *)model->data)->drawPack);
    int i, j, k;
    int cmdSize, size, partsSize;
    MeshGroup *sub;
    MeshBatch *prim = 0;
    u32 *p;
    model->flags |= 0x20;
    if (((ModelData *)model->data)->materialCount) {
        cmdSize = 0;
        if (((int)model->flags) & 0x100) {
            for (i = 0; i < ((ModelData *)model->data)->materialCount; i++)
                cmdSize += Model_GetTexCmdCount(model, i);
        } else {
            for (i = 0; i < ((ModelData *)model->data)->materialCount; i++)
                cmdSize += Model_GetMaterialCmdCount(model, i);
        }
        cmdSize *= 4;
        if (model->useTaggedHeap)
            model->materialBuffer = (void *)((u32 *)Heap3_NewArrayTagged(cmdSize, 1));
        else
            model->materialBuffer = (void *)((u32 *)Mem_NewArray(cmdSize));
        model->materialBufferSize = cmdSize;
        size = ((ModelData *)model->data)->materialCount * sizeof(ModelMaterialCmds);
        if (model->useTaggedHeap)
            model->materials = (void *)((ModelMaterialCmds *)Heap3_NewArrayTagged(size, 1));
        else
            model->materials = (void *)((ModelMaterialCmds *)Mem_NewArray(size));
        p = ((u32 *)model->materialBuffer);
        for (i = 0; i < ((ModelData *)model->data)->materialCount; i++) {
            ((ModelMaterialCmds *)model->materials)[i].commands = p;
            ((ModelMaterialCmds *)model->materials)[i].tween = (MaterialTween *)(0);
            ((ModelMaterialCmds *)model->materials)[i].flags =
                (((ModelData *)model->data)->materials[i].flags & 0x100) ? 2 : 0;
            if (((int)model->flags) & 0x100)
                p = (u32 *)Model_EmitTextureImage(model, (int)p, i);
            else
                p = Model_BuildMaterialCmd(model, p, i);
            *p++ = CMD(0xB, 0);
            ((ModelMaterialCmds *)model->materials)[i].alpha = 0xFF;
        }
        sceKernelDcacheWritebackRange(((ModelMaterialCmds *)model->materials), model->materialBufferSize);
    }
    model->boneCount = pack->numSets;
    model->boneBufferSize = pack->size;
    if (!(((int)model->flags) & 0x18)) {
        model->boneCount += ((ModelData *)model->data)->meshCount;
        model->boneBufferSize +=
            (((ModelData *)model->data)->meshCount * 15 - ((ModelData *)model->data)->meshCount) * 4;
    }
    if (model->boneCount) {
        Mat44A m;
        Vfpu_Mat4Identity(&m);
        if (model->useTaggedHeap) {
            model->bones = (void *)((ModelBoneCmds *)Heap3_NewArrayTagged(model->boneCount * sizeof(ModelBoneCmds), 1));
            model->boneBuffer = (void *)((u32 *)Heap3_NewArrayTagged(model->boneBufferSize, 1));
        } else {
            model->bones = (void *)((ModelBoneCmds *)Mem_NewArray(model->boneCount * sizeof(ModelBoneCmds)));
            model->boneBuffer = (void *)((u32 *)Mem_NewArray(model->boneBufferSize));
        }
        for (i = 0; i < pack->numSets; i++)
            ((ModelBoneCmds *)model->bones)[i].type = 0;
        for (; i < model->boneCount; i++)
            ((ModelBoneCmds *)model->bones)[i].type = 1;
        u32 *p = ((u32 *)model->boneBuffer);
        for (i = 0; i < model->boneCount; i++) {
            ModelBoneCmds *bone = &((ModelBoneCmds *)model->bones)[i];
            bone->commands = p;
            switch (bone->type) {
            case 0:
                for (j = 0; j < pack->sets[i].count; j++) {
                    *p++ = 0xFF000000;
                    *p++ = 0x2A000000 | j * 12;
                    PUTM(p, 0x2B)
                }
                break;
            case 1:
                *p++ = 0x3A000000;
                PUTM(p, 0x3B)
                break;
            }
            *p++ = CMD(0xB, 0);
        }
        sceKernelDcacheWritebackRange(((u32 *)model->boneBuffer), model->boneBufferSize);
    }
    size = 0;
    for (i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        ModelMesh *part = &((ModelData *)model->data)->meshes[i];
        size += 2;
        if (!(((int)model->flags) & 0x18))
            size += 2;
        for (j = 0; j < part->count; j++) {
            sub = &part->groups[j];
            if (sub->material != -1) {
                if (((int)model->flags) & 0x100)
                    size += 2;
                else if (((int)model->flags) & 0x800)
                    size += 2;
                else {
                    size += 2;
                    size += 2;
                }
            }
            for (k = 0; k < sub->count; k++) {
                prim = &sub->batches[k];
                if (prim->type != 0 && prim->type != 3 && prim->format)
                    size += 2;
                size += 2;
            }
        }
        if (!(((int)model->flags) & 0x18))
            size++;
    }
    if (((int)model->flags) & 0x18)
        size++;
    size = size * 4;
    model->partBufferSize = size;
    if (model->useTaggedHeap)
        model->partBuffer = (void *)((u32 *)Heap3_NewArrayTagged(size, 1));
    else
        model->partBuffer = (void *)((u32 *)Mem_NewArray(size));
    partsSize = ((ModelData *)model->data)->meshCount * sizeof(ModelPartCmds);
    if (model->useTaggedHeap)
        model->parts = (void *)((ModelPartCmds *)Heap3_NewArrayTagged(partsSize, 1));
    else
        model->parts = (void *)((ModelPartCmds *)Mem_NewArray(partsSize));
    p = ((u32 *)model->partBuffer);
    for (i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        ModelMesh *part = &((ModelData *)model->data)->meshes[i];
        ((ModelPartCmds *)model->parts)[i].commands = p;
        ((ModelPartCmds *)model->parts)[i].flags = 0;
        ((ModelPartCmds *)model->parts)[i].tweens = (BoneTweens *)(0);
        PUTADR(p, 8, ((ModelPartCmds *)model->parts)[i].commands + 2)
        if (!(((int)model->flags) & 0x18))
            CALL(p, ((ModelBoneCmds *)model->bones)[i + pack->numSets].commands)
        for (j = 0; j < part->count; j++) {
            sub = &part->groups[j];
            if (sub->material != -1) {
                if (((int)model->flags) & 0x100)
                    CALL(p, ((ModelMaterialCmds *)model->materials)[sub->material].commands)
                else if (((int)model->flags) & 0x800)
                    CALL(p, ((ModelMaterialCmds *)model->materials)[sub->material].commands)
                else {
                    CALL(p, ((ModelMaterialCmds *)model->materials)[sub->material].commands)
                    CALL(p, pack->mats[sub->material].cmds)
                }
            }
            for (k = 0; k < sub->count; k++) {
                prim = &sub->batches[k];
                if (prim->type != 0 && prim->type != 3 && prim->format) {
                    for (int s = 0; s < pack->numSets; s++) {
                        ModelBoneSet *set = &pack->sets[s];
                        if (set->count == prim->format) {
                            int b;
                            for (b = 0; b < set->count; b++)
                                if (set->bones[b] != ((int *)prim->parameter)[b])
                                    break;
                            if (b == set->count) {
                                CALL(p, ((ModelBoneCmds *)model->bones)[s].commands)
                                break;
                            }
                        }
                    }
                }
                CALL(p, pack->prims[i][j][k])
            }
        }
        ((ModelPartCmds *)model->parts)[i].end = p;
        if (!(((int)model->flags) & 0x18))
            *p++ = CMD(0xB, 0);
    }
    if (((int)model->flags) & 0x18)
        *p++ = CMD(0xB, 0);
    sceKernelDcacheWritebackRange(((u32 *)model->partBuffer), model->partBufferSize);
    return 1;
}

struct Track {
    int f0, f4, f8, fC;
    BoneTween tw[3];
};

struct Bone {
    char pad0[0x24];
    int mtx;
    char pad28[0x10];
};

inline void Copy(Vec3WA &o, const Vec3Copy &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3Copy r;
    Vec3Copy *pr = &r;
    Vfpu_Vec3Add(pr, &a, &b);
    Copy(o, r);
}

inline void Mul(Vec3WA &o, const Vec3WA &a, float k)
{
    Vec3Copy r;
    Vfpu_Vec3Scale(&r, &a, k);
    Copy(o, r);
}

inline void AddTo(Vec3WA *o, const Vec3WA &d)
{
    Vec3WA t;
    Vec3WA *pt = &t;
    Add(t, *o, d);
    *o = t;
}

inline void Scale(Mat44A *d, const Vec4A &s)
{
    Mat44A m;
    Vfpu_Mat4Identity(&m);
    m.m[0][0] = s.x;
    m.m[1][1] = s.y;
    m.m[2][2] = s.z;
    Vfpu_Mat4Mul(d, d, &m);
}

void Model_UpdateBoneTweens(Model *model)
{
    BoneTween *tw = 0;
    if (!(((int)model->flags) & 0x200))
        return;
    for (int i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        Bone *bone = &((Bone *)((ModelData *)model->data)->meshes)[i];
        Track *track = ((Track *)((ModelPartCmds *)model->parts)[i].tweens);
        if (!track)
            continue;
        int active = 0;
        for (int j = 0; j < 3; j++) {
            switch (j) {
            case 0:
                tw = &((Track *)((ModelPartCmds *)model->parts)[i].tweens)->tw[0];
                break;
            case 1:
                tw = &((Track *)((ModelPartCmds *)model->parts)[i].tweens)->tw[1];
                break;
            case 2:
                tw = &((Track *)((ModelPartCmds *)model->parts)[i].tweens)->tw[2];
                break;
            }
            if (tw->mode)
                switch (tw->mode) {
                case 1: {
                    tw->time++;
                    if (tw->time >= tw->duration)
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->to);
                    else {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        Sub(c, (*(Vec3WA *)&tw->to), (*(Vec3WA *)&tw->from));
                        Mul(b, c, 1.0f / (float)tw->duration);
                        Mul(a, b, (float)tw->time);
                        Add(r, (*(Vec3WA *)&tw->from), a);
                        (*(Vec3WA *)&tw->current) = r;
                    }
                    active = 1;
                    break;
                }
                case 2: {
                    int t = ++tw->time, d = tw->duration;
                    if (t >= d)
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->to);
                    else {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        t *= t;
                        d *= d;
                        while (t > 0x40000) {
                            t /= 2;
                            d /= 2;
                        }
                        Sub(c, (*(Vec3WA *)&tw->to), (*(Vec3WA *)&tw->from));
                        Mul(b, c, (float)t);
                        Mul(a, b, 1.0f / (float)d);
                        Add(r, (*(Vec3WA *)&tw->from), a);
                        (*(Vec3WA *)&tw->current) = r;
                    }
                    active = 1;
                    break;
                }
                case 3: {
                    int t = ++tw->time, d = tw->duration;
                    if (t >= d)
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->to);
                    else {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        t = d - t;
                        t *= t;
                        d *= d;
                        while (t > 0x40000) {
                            t /= 2;
                            d /= 2;
                        }
                        Sub(c, (*(Vec3WA *)&tw->from), (*(Vec3WA *)&tw->to));
                        Mul(b, c, (float)t);
                        Mul(a, b, 1.0f / (float)d);
                        Add(r, (*(Vec3WA *)&tw->to), a);
                        (*(Vec3WA *)&tw->current) = r;
                    }
                    active = 1;
                    break;
                }
                case 4:
                    AddTo(((Vec3WA *)&tw->current), (*(Vec3WA *)&tw->step));
                    if (tw->current.x <= tw->from.x)
                        tw->current.x += tw->to.x - tw->from.x;
                    if (tw->current.x > tw->to.x)
                        tw->current.x += tw->from.x - tw->to.x;
                    if (tw->current.y <= tw->from.y)
                        tw->current.y += tw->to.y - tw->from.y;
                    if (tw->current.y > tw->to.y)
                        tw->current.y += tw->from.y - tw->to.y;
                    if (tw->current.z <= tw->from.z)
                        tw->current.z += tw->to.z - tw->from.z;
                    if (tw->current.z > tw->to.z)
                        tw->current.z += tw->from.z - tw->to.z;
                    active = 1;
                    break;
                case 5:
                    AddTo(((Vec3WA *)&tw->current), (*(Vec3WA *)&tw->step));
                    active = 1;
                    break;
                case 6: {
                    tw->time++;
                    if (tw->time < tw->duration) {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        Sub(c, (*(Vec3WA *)&tw->to), (*(Vec3WA *)&tw->from));
                        Mul(b, c, 1.0f / (float)tw->duration);
                        Mul(a, b, (float)tw->time);
                        Add(r, (*(Vec3WA *)&tw->from), a);
                        (*(Vec3WA *)&tw->current) = r;
                    } else {
                        tw->time = 0;
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->to);
                        tw->mode = 7;
                    }
                    active = 1;
                    break;
                }
                case 7: {
                    tw->time++;
                    if (tw->time < tw->duration) {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        Sub(c, (*(Vec3WA *)&tw->from), (*(Vec3WA *)&tw->to));
                        Mul(b, c, 1.0f / (float)tw->duration);
                        Mul(a, b, (float)tw->time);
                        Add(r, (*(Vec3WA *)&tw->to), a);
                        (*(Vec3WA *)&tw->current) = r;
                    } else {
                        tw->time = 0;
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->from);
                        tw->mode = 6;
                    }
                    active = 1;
                    break;
                }
                }
        }
        if (active) {
            Vec4A v;
            Vfpu_Mat4Identity(&(*(Mat44A **)&model->boneMatrices)[bone->mtx]);
            v.x = track->tw[1].current.x;
            v.y = track->tw[1].current.y;
            v.z = track->tw[1].current.z;
            v.w = 1.0f;
            Scale(&(*(Mat44A **)&model->boneMatrices)[bone->mtx], v);
            v.x = track->tw[2].current.x * 0.017453292f;
            v.y = track->tw[2].current.y * 0.017453292f;
            v.z = track->tw[2].current.z * 0.017453292f;
            v.w = 1.0f;
            sceVfpuMatrix4Rot(
                &(*(Mat44A **)&model->boneMatrices)[bone->mtx], &(*(Mat44A **)&model->boneMatrices)[bone->mtx], &v);
            v.x = track->tw[0].current.x;
            v.y = track->tw[0].current.y;
            v.z = track->tw[0].current.z;
            v.w = 1.0f;
            Vfpu_Mat4Translate(
                &(*(Mat44A **)&model->boneMatrices)[bone->mtx], &(*(Mat44A **)&model->boneMatrices)[bone->mtx], &v);
            Vfpu_Mat4Mul(&(*(Mat44A **)&model->boneMatrices)[bone->mtx], &(*(Mat44A **)&model->boneMatrices)[bone->mtx],
                &(*(Mat44A **)&model->skinMatrices)[bone->mtx]);
        }
    }
}

int Model_EnableClip(Model *model)
{
    model->flags |= 0x8000;
    return 0;
}
