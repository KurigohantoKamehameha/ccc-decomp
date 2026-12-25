#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

extern "C" {
void TexRef_SetTexture(struct TexRef *);

void Model_ClearMaterialAnim(Model *model)
{
    int i;
    if (((struct ModelData *)model->data)) {
        for (i = 0; i < ((struct ModelData *)model->data)->textureCount; i++) {
            if (((struct ModelData *)model->data)->textures[i].texture)
                TexRef_SetTexture(&((struct TexRef *)model->textures)[i]);
        }
    }
    model->materialAnim = 0;
}
}
