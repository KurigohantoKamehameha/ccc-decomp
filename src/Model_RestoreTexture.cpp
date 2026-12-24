#include "game/model.h"
#include "game/model_data.h"
#include "game/model_parts.h"
#include "game/libc_funcs.h"
#include "game/model_funcs.h"
#include "game/tex_ref_funcs.h"

extern "C" {
void Model_RestoreTexture(Model *o, char *s)
{
    int i, j;
    if (((ModelData *)o->data)) {
        for (i = 0; i < ((ModelData *)o->data)->textureCount; i++) {
            if (strstr(((struct ModelTexture *)((ModelData *)o->data)->textures)[i].name, s) &&
                ((struct ModelTexture *)((ModelData *)o->data)->textures)[i].texture) {
                if ((((ModelData *)o->data)->flags & 4) == 0) {
                    TexRef_SetTexture((TexRef *)(((char *)o->textures) + i * 0x18),
                        ((struct ModelTexture *)((ModelData *)o->data)->textures)[i].texture);
                } else {
                    void *p = ((ModelData *)o->data)->textureResources[i];
                    if (p)
                        TexRef_SetTexture((TexRef *)(((char *)o->textures) + i * 0x18), p);
                    else
                        TexRef_SetTexture((TexRef *)(((char *)o->textures) + i * 0x18),
                            ((struct ModelTexture *)((ModelData *)o->data)->textures)[i].texture);
                }
                for (j = 0; j < ((ModelData *)o->data)->materialCount; j++) {
                    if (((struct ModelMaterial *)((ModelData *)o->data)->materials)[j].texture == i)
                        ((ModelMaterialCmds *)o->materials)[j].flags |= 4;
                }
            }
        }
    }
}
}
