#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

extern "C" {
int TexRef_WriteImageCmds(TexRef *, int, int);
int TexRef_WriteClutCmds(TexRef *, int);

int Model_EmitTextureImage(Model *model, int cmd, int idx)
{
    ModelMaterial *material = &((ModelData *)model->data)->materials[idx];
    if (material->texture != -1) {
        cmd = TexRef_WriteImageCmds(&((TexRef *)model->textures)[material->texture], cmd, 0);
        cmd = TexRef_WriteClutCmds(&((TexRef *)model->textures)[material->texture], cmd);
    }
    return cmd;
}
}
