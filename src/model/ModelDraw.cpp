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
unsigned int *TexRef_WriteImageCmds(TexRef *, unsigned int *, int);
unsigned int *TexRef_WriteClutCmds(TexRef *, unsigned int *);
}

void Model_SetUvAnim(Model *model, int *anim)
{
    model->uvAnim = anim;
}

void Model_SetColorAnim(Model *model, int anim)
{
    model->colorAnim = (void *)anim;
}

void Model_SetMaterialAnim(Model *model, MaterialAnim *anim)
{
    model->materialAnim = (void *)anim;
}

int Model_FindMaterialIndex(Model *model, const char *name)
{
    int result = -1;
    int i;
    if (((ModelData *)model->data) && ((ModelData *)model->data)->materials) {
        for (i = 0; i < ((ModelData *)model->data)->materialCount; i++) {
            if (strcmp(((ModelData *)model->data)->materials[i].name, name) == 0) {
                result = i;
                break;
            }
        }
    }
    return result;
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

int Model_FindTexture(void *model, int name)
{
    return Model_GetTexture((Model *)model, Model_FindTextureIndex((Model *)model, (const char *)name));
}

int Model_FindTextureLike(Model *model, const char *name)
{
    return Model_GetTexture(model, Model_FindTextureIndexLike(model, name));
}

int Model_GetTexture(Model *model, int i)
{
    int result = 0;
    if (((ModelData *)model->data) && i >= 0 && i < ((ModelData *)model->data)->textureCount)
        result = (int)TexRef_GetTexture(&((TexRef *)model->textures)[i]);
    return result;
}

int Model_GetTextureAt(Model *model, int i)
{
    int result = 0;
    if (((ModelData *)model->data) && i >= 0 && i < ((ModelData *)model->data)->textureCount)
        result = (int)TexRef_GetTexture(&((TexRef *)model->textures)[i]);
    return result;
}

int Model_GetTextureCount(Model *model)
{
    int result = 0;
    if (((ModelData *)model->data))
        result = ((ModelData *)model->data)->textureCount;
    return result;
}

int Model_FindTextureIndexLike(Model *model, const char *name)
{
    int i, n;
    if (((struct ModelData *)model->data)) {
        n = ((struct ModelData *)model->data)->textureCount;
        for (i = 0; i < n; i++) {
            struct ModelTexture *texture = &((struct ModelData *)model->data)->textures[i];
            if (texture && strstr(texture->name, name))
                return i;
        }
    }
    return -1;
}

int Model_FindTextureIndex(Model *model, const char *name)
{
    int i, n;
    if (((struct ModelData *)model->data)) {
        n = ((struct ModelData *)model->data)->textureCount;
        for (i = 0; i < n; i++) {
            struct ModelTexture *texture = &((struct ModelData *)model->data)->textures[i];
            if (texture && strcmp(texture->name, name) == 0)
                return i;
        }
    }
    return -1;
}

void Model_ReplaceTexture(Model *model, char *name, TexRef *texRef)
{
    int i, j;
    if (((ModelData *)model->data) && name && texRef) {
        for (i = 0; i < ((ModelData *)model->data)->textureCount; i++) {
            if (strstr(((struct ModelTexture *)((ModelData *)model->data)->textures)[i].name, name)) {
                TexRef_SetTexture((TexRef *)(((char *)model->textures) + i * 0x18), texRef->texture);
                for (j = 0; j < ((ModelData *)model->data)->materialCount; j++) {
                    if (((struct ModelMaterial *)((ModelData *)model->data)->materials)[j].texture == i)
                        ((ModelMaterialCmds *)model->materials)[j].flags |= 4;
                }
            }
        }
    }
}

void Model_RestoreTexture(Model *model, char *name)
{
    int i, j;
    if (((ModelData *)model->data)) {
        for (i = 0; i < ((ModelData *)model->data)->textureCount; i++) {
            if (strstr(((struct ModelTexture *)((ModelData *)model->data)->textures)[i].name, name) &&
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

void Model_SetMaterialAlpha(Model *model, int i, unsigned char alpha)
{
    if (((ModelData *)model->data) && ((ModelMaterialCmds *)model->materials) && i >= 0 &&
        i < ((ModelData *)model->data)->materialCount)
        ((ModelMaterialCmds *)model->materials)[i].alpha = alpha;
}

void Model_SetMaterialAlphaByName(Model *model, int name, unsigned char alpha)
{
    Model_SetMaterialAlpha(model, Model_FindMaterialIndex(model, (const char *)name), alpha);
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

void Model_SetUvAnimSpeed(Model *model, float speed)
{
    model->uvSpeedScale = speed;
}

void Model_SetColorAnimSpeed(Model *model, float speed)
{
    model->colorSpeedScale = speed;
}

void Model_SetMaterialAnimSpeed(Model *model, float speed)
{
    model->materialSpeedScale = speed;
}

int Model_GetPaletteKind(Model *model, int i)
{
    int r = -1;
    Texture *texture = (Texture *)Model_GetTextureAt(model, i);
    if (texture)
        r = Palette_GetKind(texture->palette);
    return r;
}

int Model_GetPaletteFormat(Model *model, int i)
{
    int r = -1;
    Texture *texture = (Texture *)Model_GetTextureAt(model, i);
    if (texture)
        r = Palette_GetFormat(texture->palette);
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

void Model_SetFog(Model *model, float fogNear, float fogFar, int fogColor)
{
    model->fogNear = fogNear;
    model->fogFar = fogFar;
    model->fogColor = fogColor;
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
    int *cmd;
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
            cmd = (int *)*g_RenderQueue;
            cmd[0] = 0x12;
            sceVfpuMemcpy((unsigned int *)(cmd + 4), (const unsigned int *)model->matrix.m, 0x40);
            *g_RenderQueue += 0x50;
            *(int *)*g_RenderQueue = 0;
            PutCall(((int)model->partBuffer));
            cmd = (int *)*g_RenderQueue;
            cmd[0] = 0x13;
            *g_RenderQueue += 4;
            *(int *)*g_RenderQueue = 0;
        } else {
            sceGuSetMatrix(2, model->matrix.m);
            sceGuCallMode(0);
            sceGuCallList(model->partBuffer);
        }
    }
}

void Model_QueueDraw(Model *model)
{
    int i;
    unsigned int *p;
    RenderQueue_Select(1);
    p = *(unsigned int **)g_RenderQueue;
    *p = 0x12;
    sceVfpuMemcpy(p + 4, (const unsigned int *)model->matrix.m, 0x40);
    *(unsigned int **)g_RenderQueue += 0x14;
    **(unsigned int **)g_RenderQueue = 0;
    sceGuSetMatrix(2, model->matrix.m);
    sceGuCallMode(0);
    for (i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        struct ModelMesh *sub = &((ModelData *)model->data)->meshes[i];
        int j;
        int flag = 0;
        void *cmdList;
        for (j = 0; j < sub->count; j++) {
            struct MeshGroup *group = &sub->groups[j];
            if (group->material != -1 && (((ModelMaterialCmds *)model->materials)[group->material].flags & 3)) {
                flag = 1;
                break;
            }
        }
        cmdList = ((void *)((ModelPartCmds *)model->parts)[i].commands);
        if (flag) {
            unsigned int *q = *(unsigned int **)g_RenderQueue;
            q[0] = 0x1E;
            q[1] = (unsigned int)cmdList;
            *(unsigned int **)g_RenderQueue += 2;
            **(unsigned int **)g_RenderQueue = 0;
        } else {
            sceGuCallList(cmdList);
        }
    }
    **(unsigned int **)g_RenderQueue = 0x13;
    *(unsigned int **)g_RenderQueue += 1;
    **(unsigned int **)g_RenderQueue = 0;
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

void Model_ReleaseDrawLists(Model *model)
{
    if (!(((int)model->materialBuffer) == 0)) {
        Mem_FreeHeap3(model->materialBuffer);
        model->materialBuffer = (void *)0;
    }
    if (!(((int)model->materials) == 0)) {
        Model_FreeMaterialTweens(model);
        Mem_FreeHeap3(model->materials);
        model->materials = (void *)0;
    }
    if (!(((int)model->bones) == 0)) {
        Mem_FreeHeap3(model->bones);
        model->bones = (void *)0;
    }
    if (!(((int)model->boneBuffer) == 0)) {
        Mem_FreeHeap3(model->boneBuffer);
        model->boneBuffer = (void *)0;
    }
    if (!(((int)model->partBuffer) == 0)) {
        Mem_FreeHeap3(model->partBuffer);
        model->partBuffer = (void *)0;
    }
    if (!(((int)model->parts) == 0)) {
        Model_FreeBoneTweens(model);
        Mem_FreeHeap3(model->parts);
        model->parts = (void *)0;
    }
    model->flags = (model->flags & -33);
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

struct BoneTweensNew : BoneTweens {
    BoneTweensNew() {}

    static void *operator new(unsigned int n) { return Mem_New(n); }

    static void *operator new(unsigned int n, int a) { return Heap3_NewTagged(n, a); }
};

BoneTweens *Model_GetBoneTween(Model *model, const char *name)
{
    BoneTweens *res = 0;
    int i;
    if (!((ModelPartCmds *)model->parts))
        return 0;
    for (i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        char buf[0x21];
        ModelMesh *mesh = &((ModelData *)model->data)->meshes[i];
        memset(buf, 0, 0x21);
        memcpy(buf, mesh->name, 0x20);
        if (strcmp(buf, name) == 0) {
            res = ((ModelPartCmds *)model->parts)[i].tweens;
            break;
        }
    }
    if (i == ((ModelData *)model->data)->meshCount)
        return 0;
    if (!res) {
        if (model->useTaggedHeap) {
            ((ModelPartCmds *)model->parts)[i].tweens = new (1) BoneTweensNew;
        } else {
            ((ModelPartCmds *)model->parts)[i].tweens = new BoneTweensNew;
        }
        res = ((ModelPartCmds *)model->parts)[i].tweens;
        res->f0 = 0;
        *(Pos3W *)&res->position.current = Pos3W(0.0f, 0.0f, 0.0f);
        res->position.mode = 0;
        *(Pos3W *)&res->rotation.current = Pos3W(0.0f, 0.0f, 0.0f);
        res->rotation.mode = 0;
        *(Pos3W *)&res->scale.current = Pos3W(1.0f, 1.0f, 1.0f);
        res->scale.mode = 0;
    }
    return res;
}

void Model_StartBoneTween(Model *model, int name, int idx, int mode, int duration, Vec3W *v1, Vec3W *v2, Vec3W *v3)
{
    struct BoneTween *slot = 0;
    struct BoneTweens *boneTweens;
    if (idx < 0 || idx >= 3)
        return;
    boneTweens = (BoneTweens *)Model_GetBoneTween(model, (const char *)name);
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
    slot->mode = mode;
    slot->time = 0;
    slot->duration = duration;
    slot->from = *v1;
    slot->to = *v2;
    slot->step = *v3;
    slot->current = slot->from;
    model->flags |= 0x200;
}

void Model_StartUvTween(int model, int name, int mode, int duration, Vec2W *from, Vec2W *to, Vec2W *step,
    float angleFrom, float angleTo, float angleStep)
{
    MaterialTween *matTween = Model_GetMaterialTween((Model *)model, (const char *)name);
    if (matTween) {
        matTween->uv.mode = mode;
        matTween->uv.time = 0;
        matTween->uv.duration = duration;
        matTween->uv.from = *from;
        matTween->uv.to = *to;
        matTween->uv.step = *step;
        matTween->uv.current = matTween->uv.from;
        matTween->uv.angleFrom = angleFrom;
        matTween->uv.angleTo = angleTo;
        matTween->uv.angleStep = angleStep;
        matTween->uv.angle = angleFrom;
    }
}

void Model_StartColorTween(int model, int name, int mode, int duration, int from, int to, int step)
{
    MaterialTween *matTween = Model_GetMaterialTween((Model *)model, (const char *)name);
    if (matTween == 0) {
        return;
    }
    matTween->color.mode = mode;
    matTween->color.time = 0;
    matTween->color.duration = duration;
    matTween->color.from = from;
    matTween->color.to = to;
    matTween->color.step = step;
    matTween->color.current = from;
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
    PUTF(p, op, m.m[1][2])                                                                                             \
    PUTF(p, op, m.m[2][0])                                                                                             \
    PUTF(p, op, m.m[2][1]) PUTF(p, op, m.m[2][2]) PUTF(p, op, m.m[3][0]) PUTF(p, op, m.m[3][1]) PUTF(p, op, m.m[3][2])
#define PUTADR(p, op, a)                                                                                               \
    {                                                                                                                  \
        *p++ = ((u32)(a) >> 24 & 0xF) << 16 | 0x10000000;                                                              \
        *p++ = ((u32)(a) & 0xFFFFFF) | (op) << 24;                                                                     \
    }
#define CALL(p, a) PUTADR(p, 0xA, a)

int Model_BuildDrawLists(Model *model)
{
    ModelDrawPack *pack = ((ModelData *)model->data)->drawPack;
    int i, j, k;
    int cmdSize, size, partsSize;
    MeshGroup *sub;
    MeshBatch *prim = 0;
    u32 *cmd;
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
        cmd = ((u32 *)model->materialBuffer);
        for (i = 0; i < ((ModelData *)model->data)->materialCount; i++) {
            ((ModelMaterialCmds *)model->materials)[i].commands = cmd;
            ((ModelMaterialCmds *)model->materials)[i].tween = (MaterialTween *)0;
            ((ModelMaterialCmds *)model->materials)[i].flags =
                (((ModelData *)model->data)->materials[i].flags & 0x100) ? 2 : 0;
            if (((int)model->flags) & 0x100)
                cmd = Model_EmitTextureImage(model, cmd, i);
            else
                cmd = Model_BuildMaterialCmd(model, cmd, i);
            *cmd++ = CMD(0xB, 0);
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
        u32 *cmd = ((u32 *)model->boneBuffer);
        for (i = 0; i < model->boneCount; i++) {
            ModelBoneCmds *bone = &((ModelBoneCmds *)model->bones)[i];
            bone->commands = cmd;
            switch (bone->type) {
            case 0:
                for (j = 0; j < pack->sets[i].count; j++) {
                    *cmd++ = 0xFF000000;
                    *cmd++ = 0x2A000000 | j * 12;
                    PUTM(cmd, 0x2B)
                }
                break;
            case 1:
                *cmd++ = 0x3A000000;
                PUTM(cmd, 0x3B)
                break;
            }
            *cmd++ = CMD(0xB, 0);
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
    cmd = ((u32 *)model->partBuffer);
    for (i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        ModelMesh *part = &((ModelData *)model->data)->meshes[i];
        ((ModelPartCmds *)model->parts)[i].commands = cmd;
        ((ModelPartCmds *)model->parts)[i].flags = 0;
        ((ModelPartCmds *)model->parts)[i].tweens = (BoneTweens *)0;
        PUTADR(cmd, 8, ((ModelPartCmds *)model->parts)[i].commands + 2)
        if (!(((int)model->flags) & 0x18))
            CALL(cmd, ((ModelBoneCmds *)model->bones)[i + pack->numSets].commands)
        for (j = 0; j < part->count; j++) {
            sub = &part->groups[j];
            if (sub->material != -1) {
                if (((int)model->flags) & 0x100)
                    CALL(cmd, ((ModelMaterialCmds *)model->materials)[sub->material].commands)
                else if (((int)model->flags) & 0x800)
                    CALL(cmd, ((ModelMaterialCmds *)model->materials)[sub->material].commands)
                else {
                    CALL(cmd, ((ModelMaterialCmds *)model->materials)[sub->material].commands)
                    CALL(cmd, pack->mats[sub->material].cmds)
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
                                CALL(cmd, ((ModelBoneCmds *)model->bones)[s].commands)
                                break;
                            }
                        }
                    }
                }
                CALL(cmd, pack->prims[i][j][k])
            }
        }
        ((ModelPartCmds *)model->parts)[i].end = cmd;
        if (!(((int)model->flags) & 0x18))
            *cmd++ = CMD(0xB, 0);
    }
    if (((int)model->flags) & 0x18)
        *cmd++ = CMD(0xB, 0);
    sceKernelDcacheWritebackRange(((u32 *)model->partBuffer), model->partBufferSize);
    return 1;
}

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
    BoneTween *tween = 0;
    if (!(((int)model->flags) & 0x200))
        return;
    for (int i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        ModelMesh *mesh = &((ModelData *)model->data)->meshes[i];
        BoneTweens *track = ((ModelPartCmds *)model->parts)[i].tweens;
        if (!track)
            continue;
        int active = 0;
        for (int j = 0; j < 3; j++) {
            switch (j) {
            case 0:
                tween = &((ModelPartCmds *)model->parts)[i].tweens->position;
                break;
            case 1:
                tween = &((ModelPartCmds *)model->parts)[i].tweens->scale;
                break;
            case 2:
                tween = &((ModelPartCmds *)model->parts)[i].tweens->rotation;
                break;
            }
            if (tween->mode)
                switch (tween->mode) {
                case 1: {
                    tween->time++;
                    if (tween->time >= tween->duration)
                        (*(Vec3WA *)&tween->current) = (*(Vec3WA *)&tween->to);
                    else {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        Sub(c, (*(Vec3WA *)&tween->to), (*(Vec3WA *)&tween->from));
                        Mul(b, c, 1.0f / (float)tween->duration);
                        Mul(a, b, (float)tween->time);
                        Add(r, (*(Vec3WA *)&tween->from), a);
                        (*(Vec3WA *)&tween->current) = r;
                    }
                    active = 1;
                    break;
                }
                case 2: {
                    int t = ++tween->time, d = tween->duration;
                    if (t >= d)
                        (*(Vec3WA *)&tween->current) = (*(Vec3WA *)&tween->to);
                    else {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        t *= t;
                        d *= d;
                        while (t > 0x40000) {
                            t /= 2;
                            d /= 2;
                        }
                        Sub(c, (*(Vec3WA *)&tween->to), (*(Vec3WA *)&tween->from));
                        Mul(b, c, (float)t);
                        Mul(a, b, 1.0f / (float)d);
                        Add(r, (*(Vec3WA *)&tween->from), a);
                        (*(Vec3WA *)&tween->current) = r;
                    }
                    active = 1;
                    break;
                }
                case 3: {
                    int t = ++tween->time, d = tween->duration;
                    if (t >= d)
                        (*(Vec3WA *)&tween->current) = (*(Vec3WA *)&tween->to);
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
                        Sub(c, (*(Vec3WA *)&tween->from), (*(Vec3WA *)&tween->to));
                        Mul(b, c, (float)t);
                        Mul(a, b, 1.0f / (float)d);
                        Add(r, (*(Vec3WA *)&tween->to), a);
                        (*(Vec3WA *)&tween->current) = r;
                    }
                    active = 1;
                    break;
                }
                case 4:
                    AddTo(((Vec3WA *)&tween->current), (*(Vec3WA *)&tween->step));
                    if (tween->current.x <= tween->from.x)
                        tween->current.x += tween->to.x - tween->from.x;
                    if (tween->current.x > tween->to.x)
                        tween->current.x += tween->from.x - tween->to.x;
                    if (tween->current.y <= tween->from.y)
                        tween->current.y += tween->to.y - tween->from.y;
                    if (tween->current.y > tween->to.y)
                        tween->current.y += tween->from.y - tween->to.y;
                    if (tween->current.z <= tween->from.z)
                        tween->current.z += tween->to.z - tween->from.z;
                    if (tween->current.z > tween->to.z)
                        tween->current.z += tween->from.z - tween->to.z;
                    active = 1;
                    break;
                case 5:
                    AddTo(((Vec3WA *)&tween->current), (*(Vec3WA *)&tween->step));
                    active = 1;
                    break;
                case 6: {
                    tween->time++;
                    if (tween->time < tween->duration) {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        Sub(c, (*(Vec3WA *)&tween->to), (*(Vec3WA *)&tween->from));
                        Mul(b, c, 1.0f / (float)tween->duration);
                        Mul(a, b, (float)tween->time);
                        Add(r, (*(Vec3WA *)&tween->from), a);
                        (*(Vec3WA *)&tween->current) = r;
                    } else {
                        tween->time = 0;
                        (*(Vec3WA *)&tween->current) = (*(Vec3WA *)&tween->to);
                        tween->mode = 7;
                    }
                    active = 1;
                    break;
                }
                case 7: {
                    tween->time++;
                    if (tween->time < tween->duration) {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        Sub(c, (*(Vec3WA *)&tween->from), (*(Vec3WA *)&tween->to));
                        Mul(b, c, 1.0f / (float)tween->duration);
                        Mul(a, b, (float)tween->time);
                        Add(r, (*(Vec3WA *)&tween->to), a);
                        (*(Vec3WA *)&tween->current) = r;
                    } else {
                        tween->time = 0;
                        (*(Vec3WA *)&tween->current) = (*(Vec3WA *)&tween->from);
                        tween->mode = 6;
                    }
                    active = 1;
                    break;
                }
                }
        }
        if (active) {
            Vec4A v;
            Vfpu_Mat4Identity(&(*(Mat44A **)&model->boneMatrices)[mesh->bone]);
            v.x = track->scale.current.x;
            v.y = track->scale.current.y;
            v.z = track->scale.current.z;
            v.w = 1.0f;
            Scale(&(*(Mat44A **)&model->boneMatrices)[mesh->bone], v);
            v.x = track->rotation.current.x * 0.017453292f;
            v.y = track->rotation.current.y * 0.017453292f;
            v.z = track->rotation.current.z * 0.017453292f;
            v.w = 1.0f;
            sceVfpuMatrix4Rot(
                &(*(Mat44A **)&model->boneMatrices)[mesh->bone], &(*(Mat44A **)&model->boneMatrices)[mesh->bone], &v);
            v.x = track->position.current.x;
            v.y = track->position.current.y;
            v.z = track->position.current.z;
            v.w = 1.0f;
            Vfpu_Mat4Translate(
                &(*(Mat44A **)&model->boneMatrices)[mesh->bone], &(*(Mat44A **)&model->boneMatrices)[mesh->bone], &v);
            Vfpu_Mat4Mul(&(*(Mat44A **)&model->boneMatrices)[mesh->bone],
                &(*(Mat44A **)&model->boneMatrices)[mesh->bone], &(*(Mat44A **)&model->skinMatrices)[mesh->bone]);
        }
    }
}

int Model_EnableClip(Model *model)
{
    model->flags |= 0x8000;
    return 0;
}

struct MaterialTweenNew : MaterialTween {
    MaterialTweenNew() {}

    static void *operator new(unsigned int n) { return Mem_New(n); }

    static void *operator new(unsigned int n, int a) { return Heap3_NewTagged(n, a); }
};

MaterialTween *Model_GetMaterialTween(Model *model, const char *name)
{
    MaterialTween *res = 0;
    int i;
    if (!((ModelMaterialCmds *)model->materials))
        return 0;
    for (i = 0; i < ((ModelData *)model->data)->materialCount; i++) {
        char buf[0x21];
        ModelMaterial *material = &((ModelData *)model->data)->materials[i];
        memset(buf, 0, 0x21);
        memcpy(buf, material->name, 0x20);
        if (strcmp(buf, name) == 0) {
            res = ((ModelMaterialCmds *)model->materials)[i].tween;
            break;
        }
    }
    if (i == ((ModelData *)model->data)->materialCount)
        return 0;
    if (!res) {
        if (model->useTaggedHeap) {
            ((ModelMaterialCmds *)model->materials)[i].tween = new (1) MaterialTweenNew;
        } else {
            ((ModelMaterialCmds *)model->materials)[i].tween = new MaterialTweenNew;
        }
        res = ((ModelMaterialCmds *)model->materials)[i].tween;
        res->f0 = 0;
        res->uv.mode = 0;
        *(Pos2W *)&res->uv.current = Pos2W(0.0f, 0.0f);
        *(Pos2W *)&res->offset = Pos2W(0.0f, 0.0f);
        res->uv.angle = 0.0f;
        res->color.mode = 0;
        res->color.current = 0xFF9B9B9B;
    }
    return res;
}

void Model_ClearMaterialAnim(Model *model)
{
    int i;
    if (model->data) {
        for (i = 0; i < ((ModelData *)model->data)->textureCount; i++) {
            if (((ModelData *)model->data)->textures[i].texture)
                TexRef_SetTexture(&((TexRef *)model->textures)[i], ((ModelData *)model->data)->textures[i].texture);
        }
    }
    model->materialAnim = 0;
}

unsigned int *Model_EmitTextureImage(Model *model, unsigned int *cmd, int idx)
{
    ModelMaterial *material = &((ModelData *)model->data)->materials[idx];
    if (material->texture != -1) {
        cmd = TexRef_WriteImageCmds(&((TexRef *)model->textures)[material->texture], cmd, 0);
        cmd = TexRef_WriteClutCmds(&((TexRef *)model->textures)[material->texture], cmd);
    }
    return cmd;
}

#define GE(op, v) ((op) << 24 | ((v) & 0xFFFFFF))
#define GEI(op, v) ((op) << 24 | (v))

typedef union GeFloat {
    float f;
    unsigned int u;
} GeFloat;

unsigned int *Model_BuildMaterialCmd(Model *model, unsigned int *cmd, int idx)
{
    ModelMaterial *material = &((ModelData *)model->data)->materials[idx];
    GeFloat a;
    GeFloat b;
    *cmd++ = GE(0x56, material->diffuse);
    *cmd++ = GE(0x55, material->specular);
    *cmd++ = GEI(0x58, material->specular >> 24);
    *cmd++ = GE(0x5C, (material->diffuse >> 24 & 0xFF) << 24 | 0x9B9B9B);
    *cmd++ = GEI(0x5D, material->diffuse >> 24 & 0xFF);
    a.f = 0.0f;
    *cmd++ = GEI(0x4A, a.u >> 8);
    b.f = 0.0f;
    *cmd++ = GEI(0x4B, b.u >> 8);
    if (material->texture != -1) {
        cmd = TexRef_WriteImageCmds(&((TexRef *)model->textures)[material->texture], cmd, 0);
        cmd = TexRef_WriteClutCmds(&((TexRef *)model->textures)[material->texture], cmd);
        if (model->flags & 0x2000) {
            *cmd++ = 0xC7000101;
        } else {
            int s = 0;
            int t = 0;
            if (material->flags & 0x400)
                s = 1;
            if (material->flags & 0x800)
                t = 1;
            *cmd++ = 0xC7000000 | t << 8 | s;
        }
        *cmd++ = 0x1E000001;
    } else {
        *cmd++ = 0x1E000000;
    }
    return cmd;
}
