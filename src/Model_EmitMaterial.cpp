#include "game/vec.h"
#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_data.h"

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
void RenderQueue_Select(int);
void ColorAnim_WriteColor(void *, int, unsigned int *, float);
bool MaterialAnim_GetValue(void *, ModelTexture *, int *, float);
void TexRef_SetTexture(TexRef *, int);
void TexRef_QueueImage(TexRef *, int);
void TexRef_QueueClut(TexRef *);
bool UvAnimData_GetMatrix(void *, int, Mat44 *, float);
int Model_EmitMaterial(Model *, int);
}

template <class T> static inline void Next(T *k)
{
    *g_RenderQueue = (int *)((char *)*g_RenderQueue + sizeof(T));
    **g_RenderQueue = 0;
}

static inline void PutColor(int kind, unsigned int color)
{
    ColorCmd *k = (ColorCmd *)*g_RenderQueue;
    k->op = 0x15;
    k->color = color;
    k->kind = kind;
    Next(k);
}

static inline void PutAmbient(unsigned int color)
{
    IntCmd *k = (IntCmd *)*g_RenderQueue;
    k->op = 0x1C;
    k->v = color;
    Next(k);
}

static inline void PutState(int state, unsigned char on)
{
    StateCmd *k = (StateCmd *)*g_RenderQueue;
    k->op = 0xA;
    k->state = state;
    k->on = on;
    Next(k);
}

static inline void PutWrap(int a, int b)
{
    ByteCmd *k = (ByteCmd *)*g_RenderQueue;
    k->op = 9;
    k->a = a;
    k->b = b;
    Next(k);
}

static inline void PutTexMode(unsigned int a)
{
    ByteCmd *k = (ByteCmd *)*g_RenderQueue;
    k->op = 8;
    k->a = a;
    Next(k);
}

static inline void PutUv(float u, float v)
{
    UvCmd *k = (UvCmd *)*g_RenderQueue;
    k->op = 7;
    k->u = u;
    k->v = v;
    Next(k);
}

static inline void PutBlend(int eq, int src, int dst, int fa, unsigned int fb)
{
    BlendCmd *k = (BlendCmd *)*g_RenderQueue;
    k->op = 0x10;
    k->eq = eq;
    k->src = src;
    k->dst = dst;
    k->fa = fa;
    k->fb = fb;
    Next(k);
}

static inline void PutFilter(int a, int b)
{
    FilterCmd *k = (FilterCmd *)*g_RenderQueue;
    k->op = 3;
    k->a = a;
    k->b = b;
    Next(k);
}

static inline void PutDepth(int a)
{
    IntCmd *k = (IntCmd *)*g_RenderQueue;
    k->op = 2;
    k->v = a;
    Next(k);
}

#define Alpha(c) (((c) & 0xFF000000) >> 24)

int Model_EmitMaterial(Model *o, int idx)
{
    Mat44 m;
    unsigned int col;
    int tex;
    unsigned char res = 0;
    ModelMaterial *mat = &((ModelData *)o->data)->materials[idx];
    o->alpha = 0xFF;
    RenderQueue_Select(0);
    if (o->colorAnim) {
        col = mat->diffuse;
        if (Alpha(col) < 0xFF) {
            RenderQueue_Select(1);
            res = 1;
        } else if (!(((int)mat->flags) & 0x100))
            RenderQueue_Select(0);
        ColorAnim_WriteColor(o->colorAnim, idx, &col, o->colorTime);
        unsigned char a = col >> 24 & 0xFF;
        col = 0xFF000000 | (col >> 16 & 0xFF) << 16 | (col >> 8 & 0xFF) << 8 | (col & 0xFF);
        PutColor(2, col);
        PutColor(1, col);
        PutAmbient((a & 0xFF) << 24 | 0x9B9B9B);
    } else if (o->alpha == 0xFF) {
        if (Alpha(mat->diffuse) < 0xFF || Alpha(mat->specular) < 0xFF) {
            res = 1;
            RenderQueue_Select(1);
        } else if (!(((int)mat->flags) & 0x100))
            RenderQueue_Select(0);
        PutColor(2, mat->diffuse);
        PutColor(1, mat->specular);
        PutAmbient(0xFF9B9B9B);
    } else {
        PutColor(2, mat->diffuse);
        PutColor(1, mat->specular);
        PutAmbient((o->alpha & 0xFF) << 24 | 0x9B9B9B);
        res = 1;
    }
    if (mat->texture != -1) {
        if (o->materialAnim) {
            if (MaterialAnim_GetValue(
                    o->materialAnim, &((ModelData *)o->data)->textures[mat->texture], &tex, o->materialTime))
                TexRef_SetTexture(&((TexRef *)o->textures)[mat->texture], tex);
        }
        TexRef_QueueImage(&((TexRef *)o->textures)[mat->texture], 0);
        TexRef_QueueClut(&((TexRef *)o->textures)[mat->texture]);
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
    if (o->uvAnim) {
        if (UvAnimData_GetMatrix(o->uvAnim, idx, &m, o->uvTime))
            PutUv(-m.m[3][0], m.m[3][1]);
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
    if (o->flags & 4) {
        unsigned char a = 1;
        if (((int)mat->flags) & 0x200)
            a = 0;
        PutState(7, a);
    }
    return res;
}
