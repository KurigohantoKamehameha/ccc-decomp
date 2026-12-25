#include "game/vec.h"
#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_data.h"
#include "game/tex_ref_funcs.h"
#include "game/color_anim_funcs.h"
#include "game/model_funcs.h"
#include "game/render_queue_funcs.h"

typedef unsigned long Op;

typedef struct ColorCmd {
    Op op;
    int kind;
    unsigned int color;
} ColorCmd;

typedef struct IntCmd {
    Op op;
    int v;
} IntCmd;

typedef struct StateCmd {
    Op op;
    int state;
    unsigned char on;
} StateCmd;

typedef struct ByteCmd {
    Op op;
    unsigned char a, b;
} ByteCmd;

typedef struct UvCmd {
    Op op;
    float u, v;
} UvCmd;

typedef struct BlendCmd {
    Op op;
    int eq, src, dst;
    int fa;
    unsigned int fb;
} BlendCmd;

typedef struct FilterCmd {
    Op op;
    int a, b;
} FilterCmd;

extern "C" {
extern int **g_RenderQueue;
bool MaterialAnim_GetValue(void *, ModelTexture *, int *, float);
bool UvAnimData_GetMatrix(void *, int, Mat44 *, float);
}

template <class T> static inline void Next(T *k)
{
    *g_RenderQueue = (int *)((char *)*g_RenderQueue + sizeof(T));
    **g_RenderQueue = 0;
}

static inline void PutColor(int kind, unsigned int color)
{
    ColorCmd *cmd = (ColorCmd *)*g_RenderQueue;
    cmd->op = 0x15;
    cmd->color = color;
    cmd->kind = kind;
    Next(cmd);
}

static inline void PutAmbient(unsigned int color)
{
    IntCmd *cmd = (IntCmd *)*g_RenderQueue;
    cmd->op = 0x1C;
    cmd->v = color;
    Next(cmd);
}

static inline void PutState(int state, unsigned char on)
{
    StateCmd *cmd = (StateCmd *)*g_RenderQueue;
    cmd->op = 0xA;
    cmd->state = state;
    cmd->on = on;
    Next(cmd);
}

static inline void PutWrap(int a, int b)
{
    ByteCmd *cmd = (ByteCmd *)*g_RenderQueue;
    cmd->op = 9;
    cmd->a = a;
    cmd->b = b;
    Next(cmd);
}

static inline void PutTexMode(unsigned int a)
{
    ByteCmd *cmd = (ByteCmd *)*g_RenderQueue;
    cmd->op = 8;
    cmd->a = a;
    Next(cmd);
}

static inline void PutUv(float u, float v)
{
    UvCmd *cmd = (UvCmd *)*g_RenderQueue;
    cmd->op = 7;
    cmd->u = u;
    cmd->v = v;
    Next(cmd);
}

static inline void PutBlend(int eq, int src, int dst, int fa, unsigned int fb)
{
    BlendCmd *cmd = (BlendCmd *)*g_RenderQueue;
    cmd->op = 0x10;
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
    cmd->op = 3;
    cmd->a = a;
    cmd->b = b;
    Next(cmd);
}

static inline void PutDepth(int a)
{
    IntCmd *cmd = (IntCmd *)*g_RenderQueue;
    cmd->op = 2;
    cmd->v = a;
    Next(cmd);
}

#define Alpha(c) (((c) & 0xFF000000) >> 24)

int Model_EmitMaterial(Model *model, int idx)
{
    Mat44 uvMat;
    unsigned int color;
    int texture;
    unsigned char hasAlpha = 0;
    ModelMaterial *mat = &((ModelData *)model->data)->materials[idx];
    model->alpha = 0xFF;
    RenderQueue_Select(0);
    if (model->colorAnim) {
        color = mat->diffuse;
        if (Alpha(color) < 0xFF) {
            RenderQueue_Select(1);
            hasAlpha = 1;
        } else if (!(((int)mat->flags) & 0x100))
            RenderQueue_Select(0);
        ColorAnim_WriteColor((ColorAnim *)model->colorAnim, idx, &color, model->colorTime);
        unsigned char a = color >> 24 & 0xFF;
        color = 0xFF000000 | (color >> 16 & 0xFF) << 16 | (color >> 8 & 0xFF) << 8 | (color & 0xFF);
        PutColor(2, color);
        PutColor(1, color);
        PutAmbient((a & 0xFF) << 24 | 0x9B9B9B);
    } else if (model->alpha == 0xFF) {
        if (Alpha(mat->diffuse) < 0xFF || Alpha(mat->specular) < 0xFF) {
            hasAlpha = 1;
            RenderQueue_Select(1);
        } else if (!(((int)mat->flags) & 0x100))
            RenderQueue_Select(0);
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
            if (MaterialAnim_GetValue(model->materialAnim, &((ModelData *)model->data)->textures[mat->texture],
                    &texture, model->materialTime))
                TexRef_SetTexture(&((TexRef *)model->textures)[mat->texture], (void *)texture);
        }
        TexRef_QueueImage(&((TexRef *)model->textures)[mat->texture], 0);
        TexRef_QueueClut(&((TexRef *)model->textures)[mat->texture]);
        int u = 0, v = 0;
        if (((int)mat->flags) & 0x400)
            u = 1;
        if (((int)mat->flags) & 0x800)
            v = 1;
        PutWrap(u, v);
        PutState(9, 1);
    } else {
        PutState(9, 0);
    }
    PutTexMode(1);
    PutState(5, 1);
    if (model->uvAnim) {
        if (UvAnimData_GetMatrix(model->uvAnim, idx, &uvMat, model->uvTime))
            PutUv(-uvMat.m[3][0], uvMat.m[3][1]);
        else
            PutUv(0.0f, 0.0f);
    } else {
        PutUv(0.0f, 0.0f);
    }
    if (((int)mat->flags) & 1)
        PutState(5, 0);
    else
        PutState(5, 1);
    if (((int)mat->flags) & 8)
        PutBlend(0, 2, 10, 0, -1);
    else if (((int)mat->flags) & 0x10)
        PutBlend(2, 2, 10, 0, -1);
    else
        PutBlend(0, 2, 3, 0, 0);
    {
        int f = ((int)mat->flags) & 0x20, g = ((int)mat->flags) & 0x40;
        int a = 1, b = 1;
        if (f)
            a = 0;
        if (g)
            b = 0;
        PutFilter(a, b);
    }
    if (((int)mat->flags) & 0x80)
        PutDepth(1);
    else
        PutDepth(0);
    if (model->flags & 4) {
        unsigned char a = 1;
        if (((int)mat->flags) & 0x200)
            a = 0;
        PutState(7, a);
    }
    return hasAlpha;
}
