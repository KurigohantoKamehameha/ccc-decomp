#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

extern "C" {
int TexRef_WriteImageCmds(TexRef *, int, int);
int TexRef_WriteClutCmds(TexRef *, int);

int Model_EmitTextureImage(Model *o, int v, int idx)
{
    ModelMaterial *e = &((ModelData *)o->data)->materials[idx];
    if (e->texture != -1) {
        v = TexRef_WriteImageCmds(&((TexRef *)o->textures)[e->texture], v, 0);
        v = TexRef_WriteClutCmds(&((TexRef *)o->textures)[e->texture], v);
    }
    return v;
}
}
