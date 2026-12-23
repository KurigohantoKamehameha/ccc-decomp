#include "game/vec.h"

typedef struct Mat { char pad0[0x20]; unsigned int diffuse, ambient; int f28, tex; int flags; char pad34[8]; } Mat;
typedef struct Tex { char pad0[0x30]; } Tex;
typedef struct Spr { char pad0[0x18]; } Spr;
typedef struct Mdl { char pad0[0xC]; Tex *tex; int f10; Mat *mat; } Mdl;
typedef struct Obj { int flags; Mdl *mdl; char pad8[0x138]; Spr *spr; unsigned char alpha; char pad145[3]; void *uvAnim; float uvTime; char pad150[0x50]; void *colAnim; float colTime; char pad1A8[8]; void *texAnim; float texTime; } Obj;
typedef unsigned long Op;
typedef struct ColorCmd { Op op; int kind; unsigned int color; } ColorCmd;
typedef struct IntCmd { Op op; int v; } IntCmd;
typedef struct StateCmd { Op op; int state; unsigned char on; } StateCmd;
typedef struct ByteCmd { Op op; unsigned char a, b; } ByteCmd;
typedef struct UvCmd { Op op; float u, v; } UvCmd;
typedef struct BlendCmd { Op op; int eq, src, dst; int fa; unsigned int fb; } BlendCmd;
typedef struct FilterCmd { Op op; int a, b; } FilterCmd;
extern "C" {
extern int **D_08B64DE0;
void RenderQueue_Select(int);
void ColorAnim_WriteColor(void *, int, unsigned int *, float);
bool MaterialAnim_GetValue(void *, Tex *, int *, float);
void TexRef_SetTexture(Spr *, int);
void TexRef_QueueImage(Spr *, int);
void TexRef_QueueClut(Spr *);
bool UvAnimData_GetMatrix(void *, int, Mat44 *, float);
int Model_EmitMaterial(Obj *, int);
}
template <class T> static inline void Next(T *k) { *D_08B64DE0 = (int *)((char *)*D_08B64DE0 + sizeof(T)); **D_08B64DE0 = 0; }
static inline void PutColor(int kind, unsigned int color) { ColorCmd *k = (ColorCmd *)*D_08B64DE0; k->op = 0x15; k->color = color; k->kind = kind; Next(k); }
static inline void PutAmbient(unsigned int color) { IntCmd *k = (IntCmd *)*D_08B64DE0; k->op = 0x1C; k->v = color; Next(k); }
static inline void PutState(int state, unsigned char on) { StateCmd *k = (StateCmd *)*D_08B64DE0; k->op = 0xA; k->state = state; k->on = on; Next(k); }
static inline void PutWrap(int a, int b) { ByteCmd *k = (ByteCmd *)*D_08B64DE0; k->op = 9; k->a = a; k->b = b; Next(k); }
static inline void PutTexMode(unsigned int a) { ByteCmd *k = (ByteCmd *)*D_08B64DE0; k->op = 8; k->a = a; Next(k); }
static inline void PutUv(float u, float v) { UvCmd *k = (UvCmd *)*D_08B64DE0; k->op = 7; k->u = u; k->v = v; Next(k); }
static inline void PutBlend(int eq, int src, int dst, int fa, unsigned int fb) { BlendCmd *k = (BlendCmd *)*D_08B64DE0; k->op = 0x10; k->eq = eq; k->src = src; k->dst = dst; k->fa = fa; k->fb = fb; Next(k); }
static inline void PutFilter(int a, int b) { FilterCmd *k = (FilterCmd *)*D_08B64DE0; k->op = 3; k->a = a; k->b = b; Next(k); }
static inline void PutDepth(int a) { IntCmd *k = (IntCmd *)*D_08B64DE0; k->op = 2; k->v = a; Next(k); }
#define Alpha(c) (((c) & 0xFF000000) >> 24)
int Model_EmitMaterial(Obj *o, int idx) {
    Mat44 m; unsigned int col; int tex;
    unsigned char res = 0; Mat *mat = &o->mdl->mat[idx];
    o->alpha = 0xFF;
    RenderQueue_Select(0);
    if (o->colAnim) {
        col = mat->diffuse;
        if (Alpha(col) < 0xFF) { RenderQueue_Select(1); res = 1; }
        else if (!(mat->flags & 0x100)) RenderQueue_Select(0);
        ColorAnim_WriteColor(o->colAnim, idx, &col, o->colTime);
        unsigned char a = col >> 24 & 0xFF;
        col = 0xFF000000 | (col >> 16 & 0xFF) << 16 | (col >> 8 & 0xFF) << 8 | (col & 0xFF);
        PutColor(2, col);
        PutColor(1, col);
        PutAmbient((a & 0xFF) << 24 | 0x9B9B9B);
    } else if (o->alpha == 0xFF) {
        if (Alpha(mat->diffuse) < 0xFF || Alpha(mat->ambient) < 0xFF) { res = 1; RenderQueue_Select(1); }
        else if (!(mat->flags & 0x100)) RenderQueue_Select(0);
        PutColor(2, mat->diffuse);
        PutColor(1, mat->ambient);
        PutAmbient(0xFF9B9B9B);
    } else {
        PutColor(2, mat->diffuse);
        PutColor(1, mat->ambient);
        PutAmbient((o->alpha & 0xFF) << 24 | 0x9B9B9B);
        res = 1;
    }
    if (mat->tex != -1) {
        if (o->texAnim) {
            if (MaterialAnim_GetValue(o->texAnim, &o->mdl->tex[mat->tex], &tex, o->texTime)) TexRef_SetTexture(&o->spr[mat->tex], tex);
        }
        TexRef_QueueImage(&o->spr[mat->tex], 0);
        TexRef_QueueClut(&o->spr[mat->tex]);
        int u = 0, v = 0;
        if (mat->flags & 0x400) u = 1;
        if (mat->flags & 0x800) v = 1;
        PutWrap(u, v);
        PutState(9, 1);
    } else {
        PutState(9, 0);
    }
    PutTexMode(1);
    PutState(5, 1);
    if (o->uvAnim) {
        if (UvAnimData_GetMatrix(o->uvAnim, idx, &m, o->uvTime)) PutUv(-m.m[3][0], m.m[3][1]);
        else PutUv(0.0f, 0.0f);
    } else {
        PutUv(0.0f, 0.0f);
    }
    if (mat->flags & 1) PutState(5, 0);
    else PutState(5, 1);
    if (mat->flags & 8) PutBlend(0, 2, 10, 0, -1);
    else if (mat->flags & 0x10) PutBlend(2, 2, 10, 0, -1);
    else PutBlend(0, 2, 3, 0, 0);
    { int f = mat->flags & 0x20, g = mat->flags & 0x40; int a = 1, b = 1; if (f) a = 0; if (g) b = 0; PutFilter(a, b); }
    if (mat->flags & 0x80) PutDepth(1);
    else PutDepth(0);
    if (o->flags & 4) { unsigned char a = 1; if (mat->flags & 0x200) a = 0; PutState(7, a); }
    return res;
}
