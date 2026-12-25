#include "game/model_parts.h"
#include "game/material_anim_funcs.h"
#include "game/vec.h"
#include "game/tex_ref.h"
#include "game/model_data.h"
#include "game/color_anim_funcs.h"
extern "C" {
typedef struct Over {
    char pad[0x70];
    float u, v;
    char pad78[0x14];

    union {
        unsigned int color;
        unsigned char ch[4];
    } c;
} Over;

typedef struct Model {
    int flags;
    ModelData *model;
    char pad8[0x138];
    TexRef *texs;
    unsigned char alpha;
    char p145[3];
    int uvAnim;
    float uvTime;
    char p150[0x50];
    int colAnim;
    float colTime;
    char p1A8[8];
    int texAnim;
    float texTime;
    char p1B8[0x28];
    unsigned char r, g, b;
    char p1E3[0x2D];
    ModelMaterialCmds *slots;
} Model;

typedef union GeFloat {
    float f;
    unsigned int u;
} GeFloat;

unsigned int *TexRef_WriteImageCmds(TexRef *, unsigned int *, int);
unsigned int *TexRef_WriteClutCmds(TexRef *, unsigned int *);
void TexRef_SetTexture(TexRef *, int);
int UvAnimData_GetMatrix(int, int, Mat44A *, float);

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
        model->slots[idx].flags |= 1;
    } else {
        model->slots[idx].flags &= ~1;
    }
}

int Model_PatchMaterialCmd(Model *o, unsigned int *cmd, int idx, unsigned char *fade)
{
    int ret = 0;
    ModelData *model = o->model;
    if (model && idx < model->materialCount && idx >= 0 && o->slots) {
        Over *tween = 0;
        if (o->slots && ((Over *)o->slots[idx].tween)) {
            tween = ((Over *)o->slots[idx].tween);
        }
        ModelMaterial *material = &((ModelMaterial *)model->materials)[idx];
        if (o->colAnim) {
            float f = o->alpha / 255.0f;
            unsigned int color = material->diffuse;
            ColorAnim_WriteColor((ColorAnim *)o->colAnim, idx, &color, o->colTime);
            if (tween) {
                f *= tween->c.ch[3] / 255.0f;
            }
            unsigned char a = (float)(color >> 24 & 0xFF) * f;
            color = ((0xFF000000 | (color >> 16 & 0xFF) << 16) | (color >> 8 & 0xFF) << 8) | (color & 0xFF);
            *cmd++ = GE(0x56, color);
            *cmd++ = GE(0x55, color);
            *cmd++ = GEI(0x58, color >> 24);
            *cmd++ = GE(0x5C, RGBA(o->r, o->g, o->b, a));
            *cmd++ = GEI(0x5D, a);
            SetBlend(o, idx, a);
            ret = 1;
        } else if (tween) {
            float f = o->alpha / 255.0f;
            unsigned char a = tween->c.ch[3] * f;
            unsigned int color = tween->c.color;
            *cmd++ = GE(0x56, color);
            *cmd++ = GE(0x55, color);
            *cmd++ = GEI(0x58, color >> 24);
            *cmd++ = GE(0x5C, RGBA(o->r, o->g, o->b, a));
            *cmd++ = GEI(0x5D, a);
            SetBlend(o, idx, a);
            ret = 1;
        } else if (o->flags & 0xC0) {
            float f = o->alpha / 255.0f;
            if (fade) {
                f *= *fade / 255.0f;
            }
            unsigned char a = (float)(material->diffuse >> 24 & 0xFF) * f;
            *cmd++ = GE(0x56, material->diffuse);
            *cmd++ = GE(0x55, material->specular);
            *cmd++ = GEI(0x58, material->specular >> 24);
            *cmd++ = GE(0x5C, RGBA(o->r, o->g, o->b, a));
            *cmd++ = GEI(0x5D, a);
            SetBlend(o, idx, a);
            ret = 1;
        } else {
            cmd += 5;
        }
        if (o->uvAnim) {
            Mat44A uvMat;
            if (UvAnimData_GetMatrix(o->uvAnim, idx, &uvMat, o->uvTime)) {
                *cmd++ = GEI(0x4A, Fix(-uvMat.m[3][0]));
                *cmd++ = GEI(0x4B, Fix(uvMat.m[3][1]));
                ret = 1;
            } else {
                cmd += 2;
            }
        } else if (tween) {
            *cmd++ = GEI(0x4A, Fix(-tween->u));
            *cmd++ = GEI(0x4B, Fix(tween->v));
            ret = 1;
        } else {
            *cmd++ = GEI(0x4A, Fix(0.0f));
            *cmd++ = GEI(0x4B, Fix(0.0f));
        }
        int tex = material->texture;
        if (tex != -1) {
            if (o->texAnim) {
                int id;
                model = o->model;
                ModelTexture *nm = &((ModelTexture *)model->textures)[tex];
                float texTime = o->texTime;
                id = 0;
                if (MaterialAnim_GetValue(texTime, (ModelTexture *)o->texAnim, nm, (unsigned int *)(&id))) {
                    TexRef_SetTexture(&o->texs[material->texture], id);
                    cmd = TexRef_WriteImageCmds(&o->texs[material->texture], cmd, 0);
                    TexRef_WriteClutCmds(&o->texs[material->texture], cmd);
                    ret = 1;
                }
            } else if (o->flags & 0x1000 || ((int)o->slots[idx].flags) & 4) {
                cmd = TexRef_WriteImageCmds(&o->texs[tex], cmd, 0);
                TexRef_WriteClutCmds(&o->texs[material->texture], cmd);
                ret = 1;
            }
        }
    }
    return ret;
}
}
