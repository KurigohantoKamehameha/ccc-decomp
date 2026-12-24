#include "game/model.h"
#include "game/model_data.h"
#include "game/model_parts.h"
#include "game/tex_ref.h"
#include "game/libc_funcs.h"
#include "game/model_funcs.h"
#include "game/tex_ref_funcs.h"

extern "C" {
void Model_ReplaceTexture(Model *o, char *s, TexRef *texRef)
{
    int i, j;
    if (((ModelData *)o->data) && s && texRef) {
        for (i = 0; i < ((ModelData *)o->data)->textureCount; i++) {
            if (strstr(((struct ModelTexture *)((ModelData *)o->data)->textures)[i].name, s)) {
                TexRef_SetTexture((TexRef *)(((char *)o->textures) + i * 0x18), texRef->texture);
                for (j = 0; j < ((ModelData *)o->data)->materialCount; j++) {
                    if (((struct ModelMaterial *)((ModelData *)o->data)->materials)[j].texture == i)
                        ((ModelMaterialCmds *)o->materials)[j].flags |= 4;
                }
            }
        }
    }
}
}
