#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

extern "C" {
void TexRef_SetTexture(struct TexRef *);

void Model_ClearMaterialAnim(Model *o)
{
    int i;
    if (((struct ModelData *)o->data)) {
        for (i = 0; i < ((struct ModelData *)o->data)->textureCount; i++) {
            if (((struct ModelData *)o->data)->textures[i].texture)
                TexRef_SetTexture(&((struct TexRef *)o->textures)[i]);
        }
    }
    o->materialAnim = 0;
}
}
