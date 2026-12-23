#include "game/vec.h"

extern "C" {
typedef struct Mat { char pad[0x20]; unsigned int diffuse, specular; char pad28[4]; int tex; char pad30[0xC]; } Mat;
typedef struct Tex { char pad[0x18]; } Tex;
typedef struct Name { char s[0x30]; } Name;
typedef struct Model { char pad[0xC]; Name *names; int count; Mat *mats; } Model;
typedef struct Over { char pad[0x70]; float u, v; char pad78[0x14]; union { unsigned int color; unsigned char ch[4]; } c; } Over;
typedef struct Slot { int f0; int flags; Over *over; int fC; } Slot;
typedef struct Obj { int flags; Model *model; char pad8[0x140 - 8]; Tex *texs; unsigned char alpha; char p145[3]; int uvAnim; float uvTime; char p150[0x50]; int colAnim; float colTime; char p1A8[8]; int texAnim; float texTime; char p1B8[0x28]; unsigned char r, g, b; char p1E3[0x2D]; Slot *slots; } Obj;
typedef union GeFloat { float f; unsigned int u; } GeFloat;
unsigned int *TexRef_WriteImageCmds(Tex *, unsigned int *, int);
unsigned int *TexRef_WriteClutCmds(Tex *, unsigned int *);
void TexRef_SetTexture(Tex *, int);
void ColorAnim_WriteColor(int, int, unsigned int *, float);
int UvAnimData_GetMatrix(int, int, Mat44A *, float);
int MaterialAnim_GetValue(int, Name *, int *, float);
static inline unsigned int Fix(float f) { GeFloat x; x.f = f; return x.u >> 8; }
#define GE(op, v) ((v) & 0xFFFFFF | (op) << 24)
#define GEI(op, v) ((v) | (op) << 24)
#define RGBA(r, g, b, a) ((((a) << 24 | (b) << 16) | (g) << 8) | (r))
static inline void SetBlend(Obj *o, int idx, int a) {
    if (a != 0xFF) {
        o->slots[idx].flags |= 1;
    } else {
        o->slots[idx].flags &= ~1;
    }
}
int Model_PatchMaterialCmd(Obj *o, unsigned int *p, int idx, unsigned char *fade) {
    int ret = 0;
    Model *model = o->model;
    if (model && idx < model->count && idx >= 0 && o->slots) {
        Over *ov = 0;
        if (o->slots && o->slots[idx].over) {
            ov = o->slots[idx].over;
        }
        Mat *m = &model->mats[idx];
        if (o->colAnim) {
            float f = o->alpha / 255.0f;
            unsigned int col = m->diffuse;
            ColorAnim_WriteColor(o->colAnim, idx, &col, o->colTime);
            if (ov) {
                f *= ov->c.ch[3] / 255.0f;
            }
            unsigned char a = (float)(col >> 24 & 0xFF) * f;
            col = ((0xFF000000 | (col >> 16 & 0xFF) << 16) | (col >> 8 & 0xFF) << 8) | (col & 0xFF);
            *p++ = GE(0x56, col);
            *p++ = GE(0x55, col);
            *p++ = GEI(0x58, col >> 24);
            *p++ = GE(0x5C, RGBA(o->r, o->g, o->b, a));
            *p++ = GEI(0x5D, a);
            SetBlend(o, idx, a);
            ret = 1;
        } else if (ov) {
            float f = o->alpha / 255.0f;
            unsigned char a = ov->c.ch[3] * f;
            unsigned int col = ov->c.color;
            *p++ = GE(0x56, col);
            *p++ = GE(0x55, col);
            *p++ = GEI(0x58, col >> 24);
            *p++ = GE(0x5C, RGBA(o->r, o->g, o->b, a));
            *p++ = GEI(0x5D, a);
            SetBlend(o, idx, a);
            ret = 1;
        } else if (o->flags & 0xC0) {
            float f = o->alpha / 255.0f;
            if (fade) {
                f *= *fade / 255.0f;
            }
            unsigned char a = (float)(m->diffuse >> 24 & 0xFF) * f;
            *p++ = GE(0x56, m->diffuse);
            *p++ = GE(0x55, m->specular);
            *p++ = GEI(0x58, m->specular >> 24);
            *p++ = GE(0x5C, RGBA(o->r, o->g, o->b, a));
            *p++ = GEI(0x5D, a);
            SetBlend(o, idx, a);
            ret = 1;
        } else {
            p += 5;
        }
        if (o->uvAnim) {
            Mat44A mt;
            if (UvAnimData_GetMatrix(o->uvAnim, idx, &mt, o->uvTime)) {
                *p++ = GEI(0x4A, Fix(-mt.m[3][0]));
                *p++ = GEI(0x4B, Fix(mt.m[3][1]));
                ret = 1;
            } else {
                p += 2;
            }
        } else if (ov) {
            *p++ = GEI(0x4A, Fix(-ov->u));
            *p++ = GEI(0x4B, Fix(ov->v));
            ret = 1;
        } else {
            *p++ = GEI(0x4A, Fix(0.0f));
            *p++ = GEI(0x4B, Fix(0.0f));
        }
        int tex = m->tex;
        if (tex != -1) {
            if (o->texAnim) {
                int id;
                model = o->model;
                Name *nm = &model->names[tex];
                float tm = o->texTime;
                id = 0;
                if (MaterialAnim_GetValue(o->texAnim, nm, &id, tm)) {
                    TexRef_SetTexture(&o->texs[m->tex], id);
                    p = TexRef_WriteImageCmds(&o->texs[m->tex], p, 0);
                    TexRef_WriteClutCmds(&o->texs[m->tex], p);
                    ret = 1;
                }
            } else if (o->flags & 0x1000 || o->slots[idx].flags & 4) {
                p = TexRef_WriteImageCmds(&o->texs[tex], p, 0);
                TexRef_WriteClutCmds(&o->texs[m->tex], p);
                ret = 1;
            }
        }
    }
    return ret;
}
}
