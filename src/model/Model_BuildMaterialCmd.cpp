#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

extern "C" {
#define GE(op, v) ((op) << 24 | ((v) & 0xFFFFFF))
#define GEI(op, v) ((op) << 24 | (v))

typedef union GeFloat {
    float f;
    unsigned int u;
} GeFloat;

unsigned int *TexRef_WriteImageCmds(TexRef *, unsigned int *, int);
unsigned int *TexRef_WriteClutCmds(TexRef *, unsigned int *);

unsigned int *Model_BuildMaterialCmd(Model *model, unsigned int *p, int idx)
{
    ModelMaterial *material = &((ModelData *)model->data)->materials[idx];
    GeFloat a;
    GeFloat b;
    *p++ = GE(0x56, material->diffuse);
    *p++ = GE(0x55, material->specular);
    *p++ = GEI(0x58, material->specular >> 24);
    *p++ = GE(0x5C, (material->diffuse >> 24 & 0xFF) << 24 | 0x9B9B9B);
    *p++ = GEI(0x5D, material->diffuse >> 24 & 0xFF);
    a.f = 0.0f;
    *p++ = GEI(0x4A, a.u >> 8);
    b.f = 0.0f;
    *p++ = GEI(0x4B, b.u >> 8);
    if (material->texture != -1) {
        p = TexRef_WriteImageCmds(&((TexRef *)model->textures)[material->texture], p, 0);
        p = TexRef_WriteClutCmds(&((TexRef *)model->textures)[material->texture], p);
        if (model->flags & 0x2000) {
            *p++ = 0xC7000101;
        } else {
            int s = 0;
            int t = 0;
            if (material->flags & 0x400)
                s = 1;
            if (material->flags & 0x800)
                t = 1;
            *p++ = 0xC7000000 | t << 8 | s;
        }
        *p++ = 0x1E000001;
    } else {
        *p++ = 0x1E000000;
    }
    return p;
}
}
