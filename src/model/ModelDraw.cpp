#include "game/ref.h"
#include "game/addr.h"
#include "game/chara_anim_paks_globals.h"
#include "game/color_anim_funcs.h"
#include "game/heap3_funcs.h"
#include "game/libc_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/model.h"
#include "game/model_clip_funcs.h"
#include "game/model_data.h"
#include "game/model_funcs.h"
#include "game/model_parts.h"
#include "game/new_size.h"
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
#include "game/force_inline.h"
#include "game/gu.h"
#include "game/render_queue.h"

extern "C" {
unsigned int *TexRef_WriteImageCmds(TexRef *, unsigned int *, int);
unsigned int *TexRef_WriteClutCmds(TexRef *, unsigned int *);
}

void Model_SetUvAnim(Model *model, int *anim)
{
    model->uvAnim = anim;
}

void Model_SetColorAnim(Model *model, Addr anim)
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
    if (model->flags & MODEL_HAS_DRAW_LISTS) {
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
            if (!MaterialAnim_HasFlag((MaterialAnim *)model->materialAnim, (UAddr)g_MaterialAnimEnabled))
                len = 0.0f;
            model->materialTime = len;
        }
    }
}

void Model_Draw(Model *model)
{
    if (model->flags & MODEL_HAS_DRAW_LISTS)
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

Addr Model_FindTexture(void *model, Addr name)
{
    return Model_GetTexture((Model *)model, Model_FindTextureIndex((Model *)model, (const char *)name));
}

Addr Model_FindTextureLike(Model *model, const char *name)
{
    return Model_GetTexture(model, Model_FindTextureIndexLike(model, name));
}

Addr Model_GetTexture(Model *model, int i)
{
    Addr result = 0;
    if (((ModelData *)model->data) && i >= 0 && i < ((ModelData *)model->data)->textureCount)
        result = (Addr)TexRef_GetTexture(&((TexRef *)model->textures)[i]);
    return result;
}

Addr Model_GetTextureAt(Model *model, int i)
{
    Addr result = 0;
    if (((ModelData *)model->data) && i >= 0 && i < ((ModelData *)model->data)->textureCount)
        result = (Addr)TexRef_GetTexture(&((TexRef *)model->textures)[i]);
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
                        ((ModelMaterialCmds *)model->materials)[j].flags |= MATERIAL_CMDS_TEXTURE_REPLACED;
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
                if ((((ModelData *)model->data)->flags & MODEL_DATA_OWN_TEXTURES) == 0) {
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
                        ((ModelMaterialCmds *)model->materials)[j].flags |= MATERIAL_CMDS_TEXTURE_REPLACED;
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

void Model_SetMaterialAlphaByName(Model *model, Addr name, unsigned char alpha)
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
            data->textureResources = (REF(void) *)(p);
            data = ((ModelData *)model->data);
            q = ((int *)data->textureResources);
        } else {
            h.Size(c);
            int *p = (int *)Model_NewMemoryOrFail(model, c);
            data = ((ModelData *)model->data);
            c = h.size;
            data->textureResources = (REF(void) *)(p);
            data = ((ModelData *)model->data);
            q = ((int *)data->textureResources);
        }
        if (q) {
            Clear(q, c);
            data = ((ModelData *)model->data);
        }
        int i;
        int b;
        Addr r;
        i = 0;
        if (i < data->textureCount) {
            b = 0;
            c = 0;
            do {
                r = ((Addr)((ModelTexture *)((char *)data->textures + b))->texture);
                if (r && !*(int *)((char *)((int *)data->textureResources) + c)) {
                    h.Loop(i, b, c);
                    Addr v = (Addr)TexBank_CreateResource((Texture *)r);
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
        data->flags |= MODEL_DATA_OWN_TEXTURES;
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
        ((ModelData *)model->data)->flags &= ~MODEL_DATA_OWN_TEXTURES;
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

Addr Model_GetPaletteFormat(Model *model, int i)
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
            Addr a = Model_GetPaletteKind(model, i);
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

typedef struct ColorCmd {
    unsigned int op;
    int kind;
    unsigned int color;
} ColorCmd;

typedef struct IntCmd {
    unsigned int op;
    int v;
} IntCmd;

typedef struct StateCmd {
    unsigned int op;
    int state;
    unsigned char on;
} StateCmd;

typedef struct ByteCmd {
    unsigned int op;
    unsigned char a, b;
} ByteCmd;

typedef struct UvCmd {
    unsigned int op;
    float u, v;
} UvCmd;

typedef struct BlendCmd {
    unsigned int op;
    int eq, src, dst;
    int fa;
    unsigned int fb;
} BlendCmd;

typedef struct FilterCmd {
    unsigned int op;
    int a, b;
} FilterCmd;

template <class T> static inline void Next(T *k)
{
    *g_RenderQueue += sizeof(T);
    *(int *)*g_RenderQueue = 0;
}

static inline void PutColor(int kind, unsigned int color)
{
    ColorCmd *cmd = (ColorCmd *)*g_RenderQueue;
    cmd->op = QUEUE_MATERIAL;
    cmd->color = color;
    cmd->kind = kind;
    Next(cmd);
}

static inline void PutAmbient(unsigned int color)
{
    IntCmd *cmd = (IntCmd *)*g_RenderQueue;
    cmd->op = QUEUE_AMBIENT;
    cmd->v = color;
    Next(cmd);
}

static inline void PutState(int state, unsigned char on)
{
    StateCmd *cmd = (StateCmd *)*g_RenderQueue;
    cmd->op = QUEUE_STATUS;
    cmd->state = state;
    cmd->on = on;
    Next(cmd);
}

static inline void PutWrap(int a, int b)
{
    ByteCmd *cmd = (ByteCmd *)*g_RenderQueue;
    cmd->op = QUEUE_TEX_WRAP;
    cmd->a = a;
    cmd->b = b;
    Next(cmd);
}

static inline void PutFrontFace(unsigned int a)
{
    ByteCmd *cmd = (ByteCmd *)*g_RenderQueue;
    cmd->op = QUEUE_FRONT_FACE;
    cmd->a = a;
    Next(cmd);
}

static inline void PutUv(float u, float v)
{
    UvCmd *cmd = (UvCmd *)*g_RenderQueue;
    cmd->op = QUEUE_TEX_OFFSET;
    cmd->u = u;
    cmd->v = v;
    Next(cmd);
}

static inline void PutBlend(int eq, int src, int dst, int fa, unsigned int fb)
{
    BlendCmd *cmd = (BlendCmd *)*g_RenderQueue;
    cmd->op = QUEUE_BLEND_FUNC;
    cmd->eq = eq;
    cmd->src = src;
    cmd->dst = dst;
    cmd->fa = fa;
    cmd->fb = fb;
    Next(cmd);
}

static inline void PutFilter(int a, int b)
{
    FilterCmd *cmd = (FilterCmd *)*g_RenderQueue;
    cmd->op = QUEUE_TEX_FILTER;
    cmd->a = a;
    cmd->b = b;
    Next(cmd);
}

static inline void PutDepth(int a)
{
    IntCmd *cmd = (IntCmd *)*g_RenderQueue;
    cmd->op = QUEUE_DEPTH_MASK;
    cmd->v = a;
    Next(cmd);
}

#define Alpha(c) (((c) & 0xFF000000) >> 24)

int Model_EmitMaterial(Model *model, int idx)
{
    Mat44 uvMat;
    unsigned int color;
    UAddr texture;
    unsigned char hasAlpha = 0;
    ModelMaterial *mat = &((ModelData *)model->data)->materials[idx];
    model->alpha = 0xFF;
    RenderQueue_Select(RENDER_QUEUE_MAIN);
    if (model->colorAnim) {
        color = mat->diffuse;
        if (Alpha(color) < 0xFF) {
            RenderQueue_Select(RENDER_QUEUE_OVERLAY);
            hasAlpha = 1;
        } else if (!(((int)mat->flags) & MATERIAL_TRANSPARENT))
            RenderQueue_Select(RENDER_QUEUE_MAIN);
        ColorAnim_WriteColor((ColorAnim *)model->colorAnim, idx, &color, model->colorTime);
        unsigned char a = color >> 24 & 0xFF;
        color = 0xFF000000 | (color >> 16 & 0xFF) << 16 | (color >> 8 & 0xFF) << 8 | (color & 0xFF);
        PutColor(2, color);
        PutColor(1, color);
        PutAmbient((a & 0xFF) << 24 | 0x9B9B9B);
    } else if (model->alpha == 0xFF) {
        if (Alpha(mat->diffuse) < 0xFF || Alpha(mat->specular) < 0xFF) {
            hasAlpha = 1;
            RenderQueue_Select(RENDER_QUEUE_OVERLAY);
        } else if (!(((int)mat->flags) & MATERIAL_TRANSPARENT))
            RenderQueue_Select(RENDER_QUEUE_MAIN);
        PutColor(2, mat->diffuse);
        PutColor(1, mat->specular);
        PutAmbient(0xFF9B9B9B);
    } else {
        PutColor(2, mat->diffuse);
        PutColor(1, mat->specular);
        PutAmbient((model->alpha & 0xFF) << 24 | 0x9B9B9B);
        hasAlpha = 1;
    }
    if (mat->texture != -1) {
        if (model->materialAnim) {
            if (MaterialAnim_GetValue((ModelTexture *)model->materialAnim,
                    &((ModelData *)model->data)->textures[mat->texture], &texture, model->materialTime))
                TexRef_SetTexture(&((TexRef *)model->textures)[mat->texture], (void *)texture);
        }
        TexRef_QueueImage(&((TexRef *)model->textures)[mat->texture], 0);
        TexRef_QueueClut(&((TexRef *)model->textures)[mat->texture]);
        int u = 0, v = 0;
        if (((int)mat->flags) & MATERIAL_CLAMP_U)
            u = 1;
        if (((int)mat->flags) & MATERIAL_CLAMP_V)
            v = 1;
        PutWrap(u, v);
        PutState(GU_TEXTURE, 1);
    } else {
        PutState(GU_TEXTURE, 0);
    }
    PutFrontFace(1);
    PutState(GU_CULL_FACE, 1);
    if (model->uvAnim) {
        if (UvAnimData_GetMatrix((UvAnimData *)model->uvAnim, idx, &uvMat, model->uvTime))
            PutUv(-uvMat.m[3][0], uvMat.m[3][1]);
        else
            PutUv(0.0f, 0.0f);
    } else {
        PutUv(0.0f, 0.0f);
    }
    if (((int)mat->flags) & MATERIAL_TWO_SIDED)
        PutState(GU_CULL_FACE, 0);
    else
        PutState(GU_CULL_FACE, 1);
    if (((int)mat->flags) & MATERIAL_ADDITIVE)
        PutBlend(GU_ADD, GU_SRC_ALPHA, GU_FIXED, 0, -1);
    else if (((int)mat->flags) & MATERIAL_SUBTRACTIVE)
        PutBlend(GU_REVERSE_SUBTRACT, GU_SRC_ALPHA, GU_FIXED, 0, -1);
    else
        PutBlend(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    {
        int f = ((int)mat->flags) & MATERIAL_NEAREST_MIN, g = ((int)mat->flags) & MATERIAL_NEAREST_MAG;
        int a = 1, b = 1;
        if (f)
            a = 0;
        if (g)
            b = 0;
        PutFilter(a, b);
    }
    if (((int)mat->flags) & MATERIAL_NO_DEPTH_WRITE)
        PutDepth(1);
    else
        PutDepth(0);
    if (model->flags & MODEL_FOG) {
        unsigned char a = 1;
        if (((int)mat->flags) & MATERIAL_NO_FOG)
            a = 0;
        PutState(GU_FOG, a);
    }
    return hasAlpha;
}

int Model_GetTexCmdCount(Model *model, int i)
{
    int n = 0;
    int j = ((ModelData *)model->data)->materials[i].texture;
    if (j != -1)
        n = TexRef_GetClutCmdCount(&((TexRef *)model->textures)[j]) + 7;
    return n + 1;
}

typedef struct FogCmd {
    unsigned int op;
    int color;
    float fogNear;
    float fogFar;
} FogCmd;

typedef struct CallCmd {
    unsigned int op;
    int list;
} CallCmd;

static inline void PutFog(float n, float f, int color)
{
    FogCmd *cmd = (FogCmd *)*g_RenderQueue;
    cmd->op = QUEUE_FOG;
    cmd->color = color;
    cmd->fogNear = n;
    cmd->fogFar = f;
    *g_RenderQueue += 0x10;
    *(int *)*g_RenderQueue = 0;
}

static inline void PutCall(Addr list)
{
    CallCmd *cmd = (CallCmd *)*g_RenderQueue;
    cmd->op = QUEUE_CALL_LIST;
    cmd->list = list;
    *g_RenderQueue += 8;
    *(int *)*g_RenderQueue = 0;
}

void Model_DrawSorted(Model *model)
{
    int *cmd;
    if (!(model->flags & MODEL_CLIP) || !ModelClip_Draw(model)) {
        if (!(model->flags & MODEL_TEXTURES_ONLY))
            Model_UpdateDrawLists(model);
        if (!(model->flags & MODEL_ONE_LIST)) {
            Model_QueueDraw(model);
        } else if (model->alpha != 0xFF) {
            RenderQueue_Select(RENDER_QUEUE_OVERLAY);
            if (model->flags & MODEL_OWN_FOG) {
                PutState(GU_FOG, 1);
                PutFog(model->fogNear, model->fogFar, model->fogColor);
            }
            cmd = (int *)*g_RenderQueue;
            cmd[0] = QUEUE_PUSH_MATRIX;
            sceVfpuMemcpy((unsigned int *)(cmd + 4), (const unsigned int *)model->matrix.m, 0x40);
            *g_RenderQueue += 0x50;
            *(int *)*g_RenderQueue = 0;
            PutCall(((Addr)model->partBuffer));
            cmd = (int *)*g_RenderQueue;
            cmd[0] = QUEUE_POP_MATRIX;
            *g_RenderQueue += 4;
            *(int *)*g_RenderQueue = 0;
        } else {
            sceGuSetMatrix(GU_MATRIX_WORLD, model->matrix.m);
            sceGuCallMode(0);
            sceGuCallList(model->partBuffer);
        }
    }
}

void Model_QueueDraw(Model *model)
{
    int i;
    unsigned int *p;
    RenderQueue_Select(RENDER_QUEUE_OVERLAY);
    p = *(REF(unsigned int) *)g_RenderQueue;
    *p = QUEUE_PUSH_MATRIX;
    sceVfpuMemcpy(p + 4, (const unsigned int *)model->matrix.m, 0x40);
    *(REF(unsigned int) *)g_RenderQueue += 0x14;
    **(REF(unsigned int) *)g_RenderQueue = 0;
    sceGuSetMatrix(GU_MATRIX_WORLD, model->matrix.m);
    sceGuCallMode(0);
    for (i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
        struct ModelMesh *sub = &((ModelData *)model->data)->meshes[i];
        int j;
        int flag = 0;
        void *cmdList;
        for (j = 0; j < sub->count; j++) {
            struct MeshGroup *group = &sub->groups[j];
            if (group->material != -1 && (((ModelMaterialCmds *)model->materials)[group->material].flags &
                                             (MATERIAL_CMDS_FADED | MATERIAL_CMDS_TRANSPARENT))) {
                flag = 1;
                break;
            }
        }
        cmdList = ((void *)((ModelPartCmds *)model->parts)[i].commands);
        if (flag) {
            unsigned int *q = *(REF(unsigned int) *)g_RenderQueue;
            q[0] = QUEUE_CALL_LIST;
            q[1] = (UAddr)cmdList;
            *(REF(unsigned int) *)g_RenderQueue += 2;
            **(REF(unsigned int) *)g_RenderQueue = 0;
        } else {
            sceGuCallList(cmdList);
        }
    }
    **(REF(unsigned int) *)g_RenderQueue = QUEUE_POP_MATRIX;
    *(REF(unsigned int) *)g_RenderQueue += 1;
    **(REF(unsigned int) *)g_RenderQueue = 0;
}

void Model_DrawLists(Model *model)
{
    int i;
    if (model->flags & MODEL_CLIP) {
        if (ModelClip_Draw(model))
            return;
    }
    if (!(model->flags & MODEL_TEXTURES_ONLY))
        Model_UpdateDrawLists(model);
    sceGuCallMode(0);
    if (!(model->flags & MODEL_ONE_LIST)) {
        for (i = 0; i < ((ModelData *)model->data)->meshCount; i++) {
            sceGuCallList(((ModelPartCmds *)model->parts)[i].commands);
        }
    } else {
        sceGuSetMatrix(GU_MATRIX_WORLD, model->matrix.m);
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

typedef union GeFloat {
    float f;
    unsigned int u;
} GeFloat;

static inline unsigned int Fix(float f)
{
    GeFloat x;
    x.f = f;
    return x.u >> 8;
}

#define GE(op, v) ((v) & 0xFFFFFF | (op) << 24)
#define GEI(op, v) ((v) | (op) << 24)
#define RGBA(r, g, b, a) ((((a) << 24 | (b) << 16) | (g) << 8) | (r))

static inline void SetBlend(Model *model, int idx, int a)
{
    if (a != 0xFF) {
        ((ModelMaterialCmds *)model->materials)[idx].flags |= MATERIAL_CMDS_FADED;
    } else {
        ((ModelMaterialCmds *)model->materials)[idx].flags &= ~MATERIAL_CMDS_FADED;
    }
}

int Model_PatchMaterialCmd(Model *o, unsigned int *cmd, int idx, unsigned char *fade)
{
    int ret = 0;
    ModelData *data = (ModelData *)o->data;
    if (data && idx < data->materialCount && idx >= 0 && o->materials) {
        MaterialTween *tween = 0;
        if (o->materials && ((ModelMaterialCmds *)o->materials)[idx].tween) {
            tween = ((ModelMaterialCmds *)o->materials)[idx].tween;
        }
        ModelMaterial *material = &data->materials[idx];
        if (o->colorAnim) {
            float f = o->alpha / 255.0f;
            unsigned int color = material->diffuse;
            ColorAnim_WriteColor((ColorAnim *)o->colorAnim, idx, &color, o->colorTime);
            if (tween) {
                f *= tween->color.currentBytes[3] / 255.0f;
            }
            unsigned char a = (float)(color >> 24 & 0xFF) * f;
            color = ((0xFF000000 | (color >> 16 & 0xFF) << 16) | (color >> 8 & 0xFF) << 8) | (color & 0xFF);
            *cmd++ = GE(0x56, color);
            *cmd++ = GE(0x55, color);
            *cmd++ = GEI(0x58, color >> 24);
            *cmd++ = GE(0x5C, RGBA(o->colorBytes[0], o->colorBytes[1], o->colorBytes[2], a));
            *cmd++ = GEI(0x5D, a);
            SetBlend(o, idx, a);
            ret = 1;
        } else if (tween) {
            float f = o->alpha / 255.0f;
            unsigned char a = tween->color.currentBytes[3] * f;
            unsigned int color = tween->color.current;
            *cmd++ = GE(0x56, color);
            *cmd++ = GE(0x55, color);
            *cmd++ = GEI(0x58, color >> 24);
            *cmd++ = GE(0x5C, RGBA(o->colorBytes[0], o->colorBytes[1], o->colorBytes[2], a));
            *cmd++ = GEI(0x5D, a);
            SetBlend(o, idx, a);
            ret = 1;
        } else if (o->flags & (MODEL_ALPHA_SET | MODEL_COLOR_SET)) {
            float f = o->alpha / 255.0f;
            if (fade) {
                f *= *fade / 255.0f;
            }
            unsigned char a = (float)(material->diffuse >> 24 & 0xFF) * f;
            *cmd++ = GE(0x56, material->diffuse);
            *cmd++ = GE(0x55, material->specular);
            *cmd++ = GEI(0x58, material->specular >> 24);
            *cmd++ = GE(0x5C, RGBA(o->colorBytes[0], o->colorBytes[1], o->colorBytes[2], a));
            *cmd++ = GEI(0x5D, a);
            SetBlend(o, idx, a);
            ret = 1;
        } else {
            cmd += 5;
        }
        if (o->uvAnim) {
            Mat44A uvMat;
            if (UvAnimData_GetMatrix((UvAnimData *)o->uvAnim, idx, (Mat44 *)&uvMat, o->uvTime)) {
                *cmd++ = GEI(0x4A, Fix(-uvMat.m[3][0]));
                *cmd++ = GEI(0x4B, Fix(uvMat.m[3][1]));
                ret = 1;
            } else {
                cmd += 2;
            }
        } else if (tween) {
            *cmd++ = GEI(0x4A, Fix(-tween->offset.x));
            *cmd++ = GEI(0x4B, Fix(tween->offset.y));
            ret = 1;
        } else {
            *cmd++ = GEI(0x4A, Fix(0.0f));
            *cmd++ = GEI(0x4B, Fix(0.0f));
        }
        int tex = material->texture;
        if (tex != -1) {
            if (o->materialAnim) {
                Addr id;
                data = (ModelData *)o->data;
                ModelTexture *nm = &data->textures[tex];
                float texTime = o->materialTime;
                id = 0;
                if (MaterialAnim_GetValue((ModelTexture *)o->materialAnim, nm, (UAddr *)(&id), texTime)) {
                    TexRef_SetTexture(&((TexRef *)o->textures)[material->texture], (void *)id);
                    cmd = TexRef_WriteImageCmds(&((TexRef *)o->textures)[material->texture], cmd, 0);
                    TexRef_WriteClutCmds(&((TexRef *)o->textures)[material->texture], cmd);
                    ret = 1;
                }
            } else if (o->flags & MODEL_TEXTURES_CHANGE ||
                       ((int)((ModelMaterialCmds *)o->materials)[idx].flags) & MATERIAL_CMDS_TEXTURE_REPLACED) {
                cmd = TexRef_WriteImageCmds(&((TexRef *)o->textures)[tex], cmd, 0);
                TexRef_WriteClutCmds(&((TexRef *)o->textures)[material->texture], cmd);
                ret = 1;
            }
        }
    }
    return ret;
}

void Model_ReleaseDrawLists(Model *model)
{
    if (!(((Addr)model->materialBuffer) == 0)) {
        Mem_FreeHeap3(model->materialBuffer);
        model->materialBuffer = (void *)0;
    }
    if (!(((Addr)model->materials) == 0)) {
        Model_FreeMaterialTweens(model);
        Mem_FreeHeap3(model->materials);
        model->materials = (void *)0;
    }
    if (!(((Addr)model->bones) == 0)) {
        Mem_FreeHeap3(model->bones);
        model->bones = (void *)0;
    }
    if (!(((Addr)model->boneBuffer) == 0)) {
        Mem_FreeHeap3(model->boneBuffer);
        model->boneBuffer = (void *)0;
    }
    if (!(((Addr)model->partBuffer) == 0)) {
        Mem_FreeHeap3(model->partBuffer);
        model->partBuffer = (void *)0;
    }
    if (!(((Addr)model->parts) == 0)) {
        Model_FreeBoneTweens(model);
        Mem_FreeHeap3(model->parts);
        model->parts = (void *)0;
    }
    model->flags = (model->flags & ~MODEL_HAS_DRAW_LISTS);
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
        model->flags &= ~MODEL_BONE_TWEENS;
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
        model->flags &= ~MODEL_MATERIAL_TWEENS;
    }
}

struct BoneTweensNew : BoneTweens {
    BoneTweensNew() {}

    static void *operator new(NewSize n) { return Mem_New(n); }

    static void *operator new(NewSize n, int a) { return Heap3_NewTagged(n, a); }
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
        res->position.mode = MODEL_TWEEN_OFF;
        *(Pos3W *)&res->rotation.current = Pos3W(0.0f, 0.0f, 0.0f);
        res->rotation.mode = MODEL_TWEEN_OFF;
        *(Pos3W *)&res->scale.current = Pos3W(1.0f, 1.0f, 1.0f);
        res->scale.mode = MODEL_TWEEN_OFF;
    }
    return res;
}

void Model_StartBoneTween(
    Model *model, const char *name, int idx, int mode, int duration, Vec3W *from, Vec3W *to, Vec3W *step)
{
    struct BoneTween *slot = 0;
    struct BoneTweens *boneTweens;
    if (idx < 0 || idx >= 3)
        return;
    boneTweens = (BoneTweens *)Model_GetBoneTween(model, name);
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
    slot->from = *from;
    slot->to = *to;
    slot->step = *step;
    slot->current = slot->from;
    model->flags |= MODEL_BONE_TWEENS;
}

void Model_StartUvTween(Addr model, Addr name, int mode, int duration, Vec2W *from, Vec2W *to, Vec2W *step,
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

void Model_StartColorTween(Addr model, Addr name, int mode, int duration, int from, int to, int step)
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
    Addr v = 0;
    for (i = 0; i < ((ModelData *)model->data)->materialCount; i++) {
        const char *src = ((ModelData *)model->data)->materials[i].name;
        memset(buf, 0, 0x21);
        memcpy(buf, src, 0x20);
        if (strcmp(buf, name) == 0) {
            v = (Addr)(((ModelMaterialCmds *)model->materials)[i].tween);
            break;
        }
    }
    if (v)
        model->flags |= MODEL_MATERIAL_TWEENS;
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

FORCE_INLINE void NewBoneBuffers(Model *model)
{
    if (model->useTaggedHeap) {
        model->bones = (void *)((ModelBoneCmds *)Heap3_NewArrayTagged(model->boneCount * sizeof(ModelBoneCmds), 1));
        model->boneBuffer = (void *)((u32 *)Heap3_NewArrayTagged(model->boneBufferSize, 1));
    } else {
        model->bones = (void *)((ModelBoneCmds *)Mem_NewArray(model->boneCount * sizeof(ModelBoneCmds)));
        model->boneBuffer = (void *)((u32 *)Mem_NewArray(model->boneBufferSize));
    }
}

int Model_BuildDrawLists(Model *model)
{
    ModelDrawPack *pack = ((ModelData *)model->data)->drawPack;
    int i, j, k;
    int cmdSize, size, partsSize;
    MeshGroup *sub;
    MeshBatch *prim = 0;
    u32 *cmd;
    model->flags |= MODEL_HAS_DRAW_LISTS;
    if (((ModelData *)model->data)->materialCount) {
        cmdSize = 0;
        if (((int)model->flags) & MODEL_TEXTURES_ONLY) {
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
                (((ModelData *)model->data)->materials[i].flags & MATERIAL_TRANSPARENT) ? MATERIAL_CMDS_TRANSPARENT : 0;
            if (((int)model->flags) & MODEL_TEXTURES_ONLY)
                cmd = Model_EmitTextureImage(model, cmd, i);
            else
                cmd = Model_BuildMaterialCmd(model, cmd, i);
            *cmd++ = CMD(0xB, 0);
            ((ModelMaterialCmds *)model->materials)[i].alpha = 0xFF;
        }
        // Original bug: flushes the list of materials instead of the command buffer.
        sceKernelDcacheWritebackRange(((ModelMaterialCmds *)model->materials), model->materialBufferSize);
    }
    model->boneCount = pack->numSets;
    model->boneBufferSize = pack->size;
    if (!(((int)model->flags) & MODEL_ONE_LIST)) {
        model->boneCount += ((ModelData *)model->data)->meshCount;
        model->boneBufferSize +=
            (((ModelData *)model->data)->meshCount * 15 - ((ModelData *)model->data)->meshCount) * 4;
    }
    if (model->boneCount) {
        Mat44A m;
        Vfpu_Mat4Identity(&m);
        NewBoneBuffers(model);
        for (i = 0; i < pack->numSets; i++)
            ((ModelBoneCmds *)model->bones)[i].type = BONE_CMDS_SKIN_MATRICES;
        for (; i < model->boneCount; i++)
            ((ModelBoneCmds *)model->bones)[i].type = BONE_CMDS_WORLD_MATRIX;
        u32 *cmd = ((u32 *)model->boneBuffer);
        for (i = 0; i < model->boneCount; i++) {
            ModelBoneCmds *bone = &((ModelBoneCmds *)model->bones)[i];
            bone->commands = cmd;
            switch (bone->type) {
            case BONE_CMDS_SKIN_MATRICES:
                for (j = 0; j < pack->sets[i].count; j++) {
                    *cmd++ = 0xFF000000;
                    *cmd++ = 0x2A000000 | j * 12;
                    PUTM(cmd, 0x2B)
                }
                break;
            case BONE_CMDS_WORLD_MATRIX:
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
        if (!(((int)model->flags) & MODEL_ONE_LIST))
            size += 2;
        for (j = 0; j < part->count; j++) {
            sub = &part->groups[j];
            if (sub->material != -1) {
                if (((int)model->flags) & MODEL_TEXTURES_ONLY)
                    size += 2;
                else if (((int)model->flags) & MODEL_NO_PACK_MATERIALS)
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
        if (!(((int)model->flags) & MODEL_ONE_LIST))
            size++;
    }
    if (((int)model->flags) & MODEL_ONE_LIST)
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
        if (!(((int)model->flags) & MODEL_ONE_LIST))
            CALL(cmd, ((ModelBoneCmds *)model->bones)[i + pack->numSets].commands)
        for (j = 0; j < part->count; j++) {
            sub = &part->groups[j];
            if (sub->material != -1) {
                if (((int)model->flags) & MODEL_TEXTURES_ONLY)
                    CALL(cmd, ((ModelMaterialCmds *)model->materials)[sub->material].commands)
                else if (((int)model->flags) & MODEL_NO_PACK_MATERIALS)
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
                                if (set->bones[b] != ((int *)AS_POINTER(prim->parameter))[b])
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
        if (!(((int)model->flags) & MODEL_ONE_LIST))
            *cmd++ = CMD(0xB, 0);
    }
    if (((int)model->flags) & MODEL_ONE_LIST)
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

FORCE_INLINE void ApplyBoneTweens(Model *model, ModelMesh *mesh, BoneTweens *track, Vec4A &v)
{
    Vfpu_Mat4Identity(&(*(REF(Mat44A) *)&model->boneMatrices)[mesh->bone]);
    v.x = track->scale.current.x;
    v.y = track->scale.current.y;
    v.z = track->scale.current.z;
    v.w = 1.0f;
    Scale(&(*(REF(Mat44A) *)&model->boneMatrices)[mesh->bone], v);
    v.x = track->rotation.current.x * 0.017453292f;
    v.y = track->rotation.current.y * 0.017453292f;
    v.z = track->rotation.current.z * 0.017453292f;
    v.w = 1.0f;
    sceVfpuMatrix4Rot(
        &(*(REF(Mat44A) *)&model->boneMatrices)[mesh->bone], &(*(REF(Mat44A) *)&model->boneMatrices)[mesh->bone], &v);
    v.x = track->position.current.x;
    v.y = track->position.current.y;
    v.z = track->position.current.z;
    v.w = 1.0f;
    Vfpu_Mat4Translate(
        &(*(REF(Mat44A) *)&model->boneMatrices)[mesh->bone], &(*(REF(Mat44A) *)&model->boneMatrices)[mesh->bone], &v);
    Vfpu_Mat4Mul(&(*(REF(Mat44A) *)&model->boneMatrices)[mesh->bone],
        &(*(REF(Mat44A) *)&model->boneMatrices)[mesh->bone], &(*(REF(Mat44A) *)&model->skinMatrices)[mesh->bone]);
}

FORCE_INLINE void LoopBoneTween(BoneTween *tween)
{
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
}

FORCE_INLINE void MoveLinear(BoneTween *tween, Vec3WA &r, Vec3WA &a, Vec3WA &b, Vec3WA &c)
{
    Vec3WA *pr = &r;
    Sub(c, (*(Vec3WA *)&tween->to), (*(Vec3WA *)&tween->from));
    Mul(b, c, 1.0f / (float)tween->duration);
    Mul(a, b, (float)tween->time);
    Add(r, (*(Vec3WA *)&tween->from), a);
    (*(Vec3WA *)&tween->current) = r;
}

FORCE_INLINE void EaseIn(BoneTween *tween, Vec3WA &r, Vec3WA &a, Vec3WA &b, Vec3WA &c, int t, int d)
{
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

FORCE_INLINE void EaseOut(BoneTween *tween, Vec3WA &r, Vec3WA &a, Vec3WA &b, Vec3WA &c, int t, int d)
{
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

FORCE_INLINE void MoveForward(BoneTween *tween, Vec3WA &r, Vec3WA &a, Vec3WA &b, Vec3WA &c)
{
    Vec3WA *pr = &r;
    Sub(c, (*(Vec3WA *)&tween->to), (*(Vec3WA *)&tween->from));
    Mul(b, c, 1.0f / (float)tween->duration);
    Mul(a, b, (float)tween->time);
    Add(r, (*(Vec3WA *)&tween->from), a);
    (*(Vec3WA *)&tween->current) = r;
}

FORCE_INLINE void MoveBack(BoneTween *tween, Vec3WA &r, Vec3WA &a, Vec3WA &b, Vec3WA &c)
{
    Vec3WA *pr = &r;
    Sub(c, (*(Vec3WA *)&tween->from), (*(Vec3WA *)&tween->to));
    Mul(b, c, 1.0f / (float)tween->duration);
    Mul(a, b, (float)tween->time);
    Add(r, (*(Vec3WA *)&tween->to), a);
    (*(Vec3WA *)&tween->current) = r;
}

void Model_UpdateBoneTweens(Model *model)
{
    BoneTween *tween = 0;
    if (!(((int)model->flags) & MODEL_BONE_TWEENS))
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
                case MODEL_TWEEN_LINEAR: {
                    tween->time++;
                    if (tween->time >= tween->duration)
                        (*(Vec3WA *)&tween->current) = (*(Vec3WA *)&tween->to);
                    else {
                        Vec3WA r, a, b, c;
                        MoveLinear(tween, r, a, b, c);
                    }
                    active = 1;
                    break;
                }
                case MODEL_TWEEN_EASE_IN: {
                    int t = ++tween->time, d = tween->duration;
                    if (t >= d)
                        (*(Vec3WA *)&tween->current) = (*(Vec3WA *)&tween->to);
                    else {
                        Vec3WA r, a, b, c;
                        EaseIn(tween, r, a, b, c, t, d);
                    }
                    active = 1;
                    break;
                }
                case MODEL_TWEEN_EASE_OUT: {
                    int t = ++tween->time, d = tween->duration;
                    if (t >= d)
                        (*(Vec3WA *)&tween->current) = (*(Vec3WA *)&tween->to);
                    else {
                        Vec3WA r, a, b, c;
                        EaseOut(tween, r, a, b, c, t, d);
                    }
                    active = 1;
                    break;
                }
                case MODEL_TWEEN_LOOP:
                    LoopBoneTween(tween);
                    active = 1;
                    break;
                case MODEL_TWEEN_SLIDE:
                    AddTo(((Vec3WA *)&tween->current), (*(Vec3WA *)&tween->step));
                    active = 1;
                    break;
                case MODEL_TWEEN_PULSE_TO_END: {
                    tween->time++;
                    if (tween->time < tween->duration) {
                        Vec3WA r, a, b, c;
                        MoveForward(tween, r, a, b, c);
                    } else {
                        tween->time = 0;
                        (*(Vec3WA *)&tween->current) = (*(Vec3WA *)&tween->to);
                        tween->mode = MODEL_TWEEN_PULSE_TO_START;
                    }
                    active = 1;
                    break;
                }
                case MODEL_TWEEN_PULSE_TO_START: {
                    tween->time++;
                    if (tween->time < tween->duration) {
                        Vec3WA r, a, b, c;
                        MoveBack(tween, r, a, b, c);
                    } else {
                        tween->time = 0;
                        (*(Vec3WA *)&tween->current) = (*(Vec3WA *)&tween->from);
                        tween->mode = MODEL_TWEEN_PULSE_TO_END;
                    }
                    active = 1;
                    break;
                }
                }
        }
        if (active) {
            Vec4A v;
            ApplyBoneTweens(model, mesh, track, v);
        }
    }
}

struct __attribute__((aligned(16))) M2 {
    float m[2][2];
};

inline Pos2W Add(const Pos2W &a, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Add(&a, &b);
    return r;
}

inline Pos2W Sub(const Pos2W &a, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Sub(&a, &b);
    return r;
}

inline Pos2W Scale(const Pos2W &a, float k)
{
    Pos2W r = Vfpu_Vec2Scale(&a, k);
    return r;
}

inline Pos2W Div(const Pos2W &a, float k)
{
    Pos2W r = Scale(a, 1.0f / k);
    return r;
}

inline Pos2W &operator+=(Pos2W &a, const Pos2W &b)
{
    a = Add(a, b);
    return a;
}

#define EACH(M) M(r) M(g) M(b) M(a)
#define LERP(A, B)                                                                                                     \
    c->cur.r = c->A.r + (c->B.r - c->A.r) / (float)c->dur * c->time;                                                   \
    c->cur.g = c->A.g + (c->B.g - c->A.g) / (float)c->dur * c->time;                                                   \
    c->cur.b = c->A.b + (c->B.b - c->A.b) / (float)c->dur * c->time;                                                   \
    c->cur.a = c->A.a + (c->B.a - c->A.a) / (float)c->dur * c->time;
#define EASE(A, B)                                                                                                     \
    c->cur.r = c->A.r + (c->B.r - c->A.r) * (float)t / (float)d;                                                       \
    c->cur.g = c->A.g + (c->B.g - c->A.g) * (float)t / (float)d;                                                       \
    c->cur.b = c->A.b + (c->B.b - c->A.b) * (float)t / (float)d;                                                       \
    c->cur.a = c->A.a + (c->B.a - c->A.a) * (float)t / (float)d;
#define STEP(k) c->cur.k += c->step.k;
#define WRAPC(k)                                                                                                       \
    if (c->cur.k <= c->from.k)                                                                                         \
        c->cur.k += c->to.k - c->from.k;                                                                               \
    if (c->cur.k > c->to.k)                                                                                            \
        c->cur.k += c->from.k - c->to.k;
#define WRAPF(v, lo, hi)                                                                                               \
    if (v <= lo)                                                                                                       \
        v += hi - lo;                                                                                                  \
    if (v > hi)                                                                                                        \
        v += lo - hi;

FORCE_INLINE void ApplyUvTween(MaterialTween *anim, UvTween *tween, M2 &m, Vec2 &out, Vec2 &v)
{
    Vfpu_Mat2Identity(&m);
    sceVfpuMatrix2RotZ(&m, &m, tween->angle);
    v.x = tween->current.x;
    v.y = tween->current.y;
    Vfpu_Mat2TransformVec2(&out, &m, &v);
    anim->offset.x = out.x;
    anim->offset.y = out.y;
}

struct ColorTween {
    int mode, time, dur;
    LayoutColor cur, from, to, step;
};

FORCE_INLINE void EaseColorIn(ColorTween *c)
{
    int t = ++c->time, d = c->dur;
    if (t >= d) {
        c->cur = c->to;
        c->mode = MODEL_TWEEN_OFF;
    } else {
        t *= t;
        d *= d;
        while (t > 0x40000) {
            t /= 2;
            d /= 2;
        }
        EASE(from, to)
    }
}

FORCE_INLINE void EaseColorOut(ColorTween *c)
{
    int t = ++c->time, d = c->dur;
    if (t >= d) {
        c->cur = c->to;
        c->mode = MODEL_TWEEN_OFF;
    } else {
        t = d - t;
        t *= t;
        d *= d;
        while (t > 0x40000) {
            t /= 2;
            d /= 2;
        }
        EASE(to, from)
    }
}

FORCE_INLINE void PulseToEnd(ColorTween *c)
{
    c->time++;
    if (c->time < c->dur) {
        LERP(from, to)
    } else {
        c->time = 0;
        c->cur.word = c->to.word;
        c->mode = MODEL_TWEEN_PULSE_TO_START;
    }
}

FORCE_INLINE void PulseToStart(ColorTween *c)
{
    c->time++;
    if (c->time < c->dur) {
        LERP(to, from)
    } else {
        c->time = 0;
        c->cur.word = c->from.word;
        c->mode = MODEL_TWEEN_PULSE_TO_END;
    }
}

FORCE_INLINE void MoveColorLinear(ColorTween *c)
{
    c->time++;
    if (c->time >= c->dur) {
        c->cur = c->to;
        c->mode = MODEL_TWEEN_OFF;
    } else {
        LERP(from, to)
    }
}

FORCE_INLINE void ScrollUv(UvTween *tween)
{
    *(Pos2W *)&tween->current += *(Pos2W *)&tween->step;
    WRAPF(tween->current.x, tween->from.x, tween->to.x)
    WRAPF(tween->current.y, tween->from.y, tween->to.y)
    tween->angle += tween->angleStep;
    WRAPF(tween->angle, tween->angleFrom, tween->angleTo)
}

void Model_UpdateMaterialTweens(Model *model)
{
    if (!(model->flags & MODEL_MATERIAL_TWEENS))
        return;
    for (int i = 0; i < ((ModelData *)model->data)->materialCount; i++) {
        MaterialTween *anim = ((ModelMaterialCmds *)model->materials)[i].tween;
        if (!anim)
            continue;
        UvTween *tween = &anim->uv;
        if (tween->mode) {
            int active = 0;
            switch (tween->mode) {
            case MODEL_TWEEN_LINEAR:
                tween->time++;
                if (tween->time >= tween->duration) {
                    tween->current = tween->to;
                    tween->angle = tween->angleTo;
                } else {
                    *(Pos2W *)&tween->current = Add(*(Pos2W *)&tween->from,
                        Scale(Div(Sub(*(Pos2W *)&tween->to, *(Pos2W *)&tween->from), (float)tween->duration),
                            (float)tween->time));
                    tween->angle = tween->angleFrom +
                                   (tween->angleTo - tween->angleFrom) / (float)tween->duration * (float)tween->time;
                }
                active = 1;
                break;
            case MODEL_TWEEN_EASE_IN: {
                int t = ++tween->time, d = tween->duration;
                if (t >= d) {
                    tween->current = tween->to;
                    tween->angle = tween->angleTo;
                } else {
                    t *= t;
                    d *= d;
                    while (t > 0x40000) {
                        t /= 2;
                        d /= 2;
                    }
                    *(Pos2W *)&tween->current = Add(*(Pos2W *)&tween->from,
                        Div(Scale(Sub(*(Pos2W *)&tween->to, *(Pos2W *)&tween->from), (float)t), (float)d));
                    tween->angle = tween->angleFrom + (tween->angleTo - tween->angleFrom) * (float)t / (float)d;
                }
                active = 1;
                break;
            }
            case MODEL_TWEEN_EASE_OUT: {
                int t = ++tween->time, d = tween->duration;
                if (t >= d) {
                    tween->current = tween->to;
                    tween->angle = tween->angleTo;
                } else {
                    t = d - t;
                    t *= t;
                    d *= d;
                    while (t > 0x40000) {
                        t /= 2;
                        d /= 2;
                    }
                    *(Pos2W *)&tween->current = Add(*(Pos2W *)&tween->to,
                        Div(Scale(Sub(*(Pos2W *)&tween->from, *(Pos2W *)&tween->to), (float)t), (float)d));
                    tween->angle = tween->angleTo + (tween->angleFrom - tween->angleTo) * (float)t / (float)d;
                }
                active = 1;
                break;
            }
            case MODEL_TWEEN_LOOP:
                ScrollUv(tween);
                active = 1;
                break;
            case MODEL_TWEEN_SLIDE:
                *(Pos2W *)&tween->current += *(Pos2W *)&tween->step;
                tween->angle += tween->angleStep;
                active = 1;
                break;
            }
            if (active) {
                M2 m;
                Vec2 out, v;
                ApplyUvTween(anim, tween, m, out, v);
            }
        }
        ColorTween *c = ((ColorTween *)&anim->color);
        if (c->mode)
            switch (c->mode) {
            case MODEL_TWEEN_LINEAR:
                MoveColorLinear(c);
                break;
            case MODEL_TWEEN_EASE_IN: {
                EaseColorIn(c);
                break;
            }
            case MODEL_TWEEN_EASE_OUT: {
                EaseColorOut(c);
                break;
            }
            case MODEL_TWEEN_LOOP:
                EACH(STEP)
                EACH(WRAPC)
                break;
            case MODEL_TWEEN_SLIDE:
                EACH(STEP)
                break;
            case MODEL_TWEEN_PULSE_TO_END:
                PulseToEnd(c);
                break;
            case MODEL_TWEEN_PULSE_TO_START:
                PulseToStart(c);
                break;
            }
    }
}

int Model_EnableClip(Model *model)
{
    model->flags |= MODEL_CLIP;
    return 0;
}

struct MaterialTweenNew : MaterialTween {
    MaterialTweenNew() {}

    static void *operator new(NewSize n) { return Mem_New(n); }

    static void *operator new(NewSize n, int a) { return Heap3_NewTagged(n, a); }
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
        res->uv.mode = MODEL_TWEEN_OFF;
        *(Pos2W *)&res->uv.current = Pos2W(0.0f, 0.0f);
        *(Pos2W *)&res->offset = Pos2W(0.0f, 0.0f);
        res->uv.angle = 0.0f;
        res->color.mode = MODEL_TWEEN_OFF;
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
        if (model->flags & MODEL_CLAMP_TEXTURES) {
            *cmd++ = 0xC7000101;
        } else {
            int s = 0;
            int t = 0;
            if (material->flags & MATERIAL_CLAMP_U)
                s = 1;
            if (material->flags & MATERIAL_CLAMP_V)
                t = 1;
            *cmd++ = 0xC7000000 | t << 8 | s;
        }
        *cmd++ = 0x1E000001;
    } else {
        *cmd++ = 0x1E000000;
    }
    return cmd;
}
