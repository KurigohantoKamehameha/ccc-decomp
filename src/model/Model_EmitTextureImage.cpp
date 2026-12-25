#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

extern "C" {
int TexRef_WriteImageCmds(TexRef *, int, int);
int TexRef_WriteClutCmds(TexRef *, int);

int Model_EmitTextureImage(Model *model, int v, int idx)
{
    ModelMaterial *material = &((ModelData *)model->data)->materials[idx];
    if (material->texture != -1) {
        v = TexRef_WriteImageCmds(&((TexRef *)model->textures)[material->texture], v, 0);
        v = TexRef_WriteClutCmds(&((TexRef *)model->textures)[material->texture], v);
    }
    return v;
}
}
